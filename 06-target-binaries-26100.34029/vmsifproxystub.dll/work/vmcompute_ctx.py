import sys, uuid

path = r"C:\Windows\System32\vmcompute.exe"
GUID = uuid.UUID('{71710533-BEBA-4937-8319-B5DBEF9CCC36}')
needle = GUID.bytes_le
d = open(path, 'rb').read()

def ascii_around(d, off, before=400, after=400):
    s = max(0, off - before); e = min(len(d), off + after)
    seg = d[s:e]
    cur = bytearray(); strings = []
    for b in seg:
        if 32 <= b < 127:
            cur.append(b)
        else:
            if len(cur) >= 5: strings.append(cur.decode('ascii'))
            cur = bytearray()
    if len(cur) >= 5: strings.append(cur.decode('ascii'))
    return strings

# utf16
def utf16_around(d, off, before=600, after=600):
    s = max(0, off - before); e = min(len(d), off + after)
    seg = d[s:e]
    out = []; i = 0
    while i < len(seg) - 1:
        start = i; chars = []
        while i < len(seg) - 1 and 32 <= seg[i] < 127 and seg[i+1] == 0:
            chars.append(chr(seg[i])); i += 2
        if len(chars) >= 5:
            out.append(''.join(chars)); i = start + 1
        else:
            i = start + 1
    return out

idx = d.find(needle)
n = 0
while idx != -1:
    n += 1
    print(f"===== occurrence {n} at file offset 0x{idx:X} =====")
    print("  ASCII nearby:")
    for s in ascii_around(d, idx):
        print(f"    | {s}")
    print("  UTF16 nearby:")
    for s in utf16_around(d, idx):
        print(f"    | {s}")
    idx = d.find(needle, idx + 1)

# also search the string IVmsManagementEvents in vmcompute
for pat in [b'IVmsManagementEvents', 'IVmsManagementEvents'.encode('utf-16-le'), b'VmsManagement', 'VmsManagement'.encode('utf-16-le')]:
    i = d.find(pat)
    cnt = 0
    while i != -1 and cnt < 6:
        print(f"pattern {pat[:20]}... at 0x{i:X}")
        cnt += 1
        i = d.find(pat, i + 1)
