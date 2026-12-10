import pefile, sys, uuid, struct

path = sys.argv[1]
pe = pefile.PE(path, fast_load=True)
pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_EXPORT']])
ib = pe.OPTIONAL_HEADER.ImageBase
data = pe.get_memory_mapped_image()

print(f"ImageBase 0x{ib:X}, mapped image size 0x{len(data):X}")

# --- scan .rdata for GUID-shaped blobs (v4 variant, plausible) ---
print("\n===== candidate GUIDs in .rdata (16-byte aligned) =====")
rdata = None
for s in pe.sections:
    if s.Name.startswith(b'.rdata'):
        rdata = s
if rdata:
    base = rdata.VirtualAddress
    size = rdata.Misc_VirtualSize
    seen = set()
    for off in range(base, base + size - 16, 4):
        blob = data[off:off+16]
        g = uuid.UUID(bytes_le=blob)
        # filter: version nibble 1-5 and variant 10xx to cut noise
        if g.version is not None and 1 <= g.version <= 5:
            va = ib + off
            if g not in seen:
                seen.add(g)
                print(f"  RVA 0x{off:X}  VA 0x{va:X}  {{{g}}}")
            else:
                print(f"  RVA 0x{off:X}  VA 0x{va:X}  {{{g}}}  (dup)")

# --- dump full .rdata as hex+ascii in chunks for manual struct review ---
print("\n===== .rdata pointer-filled quadwords (likely vtables/struct tables) =====")
for off in range(base, base + size - 8, 8):
    q = struct.unpack_from('<Q', data, off)[0]
    if ib <= q < ib + len(data):
        print(f"  RVA 0x{off:X}  VA 0x{ib+off:X} -> 0x{q:X}  (RVA 0x{q-ib:X})")
