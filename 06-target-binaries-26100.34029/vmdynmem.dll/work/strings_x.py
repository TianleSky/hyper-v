import struct, sys, re, json

path = sys.argv[1]
data = open(path, 'rb').read()

pe = struct.unpack_from('<I', data, 0x3c)[0]
coff = pe + 4
machine, nsec, tds, tptr, nsym, osz, chars = struct.unpack_from('<HHIIIHH', data, coff)
opt = coff + 20
magic = struct.unpack_from('<H', data, opt)[0]
image_base = struct.unpack_from('<Q', data, opt + 24)[0]
secs = []
so = opt + osz
for i in range(nsec):
    name, vsz, va, rsz, ra = struct.unpack_from('<8sIIII', data, so + i*40)
    secs.append((name.rstrip(b'\x00').decode(errors='replace'), vsz, va, rsz, ra))

def off2rva(off):
    for n, vsz, va, rsz, ra in secs:
        if ra <= off < ra + rsz:
            return va + (off - ra)
    return None

out = []
# ascii strings len>=5
for m in re.finditer(rb'[\x20-\x7e]{5,}', data):
    s = m.group().decode()
    rva = off2rva(m.start())
    out.append((rva, 'A', s))
# utf-16le strings len>=4
for m in re.finditer(rb'(?:[\x20-\x7e]\x00){4,}', data):
    s = m.group().decode('utf-16le')
    rva = off2rva(m.start())
    out.append((rva, 'W', s))

out.sort(key=lambda t: (t[0] is None, t[0]))
for rva, typ, s in out:
    print(('rva=0x%06x' % rva) if rva is not None else 'rva=??', typ, repr(s))
