import struct, sys

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsifcore.dll\vmsifcore.dll"
data = open(path, "rb").read()
IMG = 0x180000000

def rva2off(rva):
    # this file: raw pointer == rva for all mapped sections (verified)
    return rva

def read_wstr(off):
    end = data.index(b"\x00\x00", off)
    if end % 2: end += 1
    s = data[off:end].decode("utf-16le", errors="replace")
    return s

def ctl_decode(code):
    dev = code >> 16
    access = (code >> 14) & 3
    func = (code >> 2) & 0xFFF
    method = code & 3
    return f"dev={dev:#06x} acc={access} func={func} meth={method}"

def va2off(va):
    return va - IMG

out = open(r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsifcore.dll\work\ioctl_codes.txt", "w", encoding="utf-8")

# IOCTL table: entries of 24 bytes at VA 0x18001b040
base = 0x1b040
idx = 0
out.write("# idx | entryVA | code1(hex, decoded) | code2(hex, decoded) | name\n")
while True:
    off = base + idx * 0x18
    a, b, nameptr = struct.unpack_from("<IIQ", data, off)
    if not (0x180010000 <= nameptr < 0x180020000):
        break
    name_off = va2off(nameptr)
    try:
        name = read_wstr(name_off)
    except Exception as e:
        name = f"<unreadable {e}>"
    out.write(f"{idx:3d} | {IMG+off:#x} | {a:#010x} ({ctl_decode(a)}) | {b:#010x} ({ctl_decode(b)}) | {name}\n")
    idx += 1
out.write(f"# total entries: {idx}\n")
out.write(f"# table ends at VA {IMG + base + idx*0x18:#x}\n\n")

# dump header region and tail region as qwords
out.write("# .data 0x18001b000..0x18001b040 (header region):\n")
for off in range(0x1b000, 0x1b040, 8):
    v = struct.unpack_from("<Q", data, off)[0]
    out.write(f"  {IMG+off:#x}: {v:#018x}\n")
out.write("\n# tail after table (next 0x100 bytes):\n")
tail = base + idx * 0x18
for off in range(tail, min(tail + 0x100, len(data)), 8):
    v = struct.unpack_from("<Q", data, off)[0]
    out.write(f"  {IMG+off:#x}: {v:#018x}\n")

out.close()
print(f"extracted {idx} entries -> ioctl_codes.txt")

# capability inference DB: dump the region 0x1ba00..0x1c600 with annotation of string refs
out2 = open(r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsifcore.dll\work\caps_db.txt", "w", encoding="utf-8")
out2.write("# qword dump of .data 0x18001b900..0x18001c600; annotate qwords that are pointers to UTF-16 strings\n")
for off in range(0x1b900, 0x1c600, 8):
    v = struct.unpack_from("<Q", data, off)[0]
    ann = ""
    if 0x180010000 <= v < 0x180018000:
        try:
            s = read_wstr(va2off(v))
            if s and all(0x20 <= ord(c) <= 0x7e for c in s[:40]):
                ann = f'  ; "{s[:70]}"'
        except Exception:
            pass
    out2.write(f"{IMG+off:#x}: {v:#018x}{ann}\n")
out2.close()
print("dumped caps region -> caps_db.txt")
