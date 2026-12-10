import struct, sys

data = open('vmicvdev.dll', 'rb').read()

def rva2off(rva):
    # sections from earlier recon
    secs = [('.text',0x1000,0x2add0,0x1000), ('fothk',0x2c000,0x1000,0x2c000), ('.rdata',0x2d000,0x11e64,0x2d000),
            ('.data',0x3f000,0xaca0,0x3f000), ('.pdata',0x4a000,0x2334,0x49000), ('.rsrc',0x4d000,0x16f8,0x4c000),
            ('.reloc',0x4f000,0x50c,0x4e000)]
    for nm, va, vs, rp in secs:
        if va <= rva < va + max(vs, 0x1000):
            return rp + (rva - va)
    return None

def guid_at(off):
    d1, d2, d3 = struct.unpack_from('<IHH', data, off)
    d4 = data[off+8:off+16]
    return f"{{{d1:08X}-{d2:04X}-{d3:04X}-{d4[:2].hex().upper()}-{d4[2:].hex().upper()}}}"

for name, base in [('TypeGuids', 0x48ee0), ('InstanceGuids', 0x48e50)]:
    print(f"=== {name} @ RVA 0x{base:x} (9 entries) ===")
    for i in range(9):
        off = rva2off(base + i*0x10)
        if off is None:
            print(f"  [{i}] <unmapped>")
            continue
        raw = data[off:off+16]
        if all(b == 0 for b in raw):
            print(f"  [{i}] NULL")
        else:
            print(f"  [{i}] {guid_at(off)}")
