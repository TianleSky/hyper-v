import struct, sys, json

path = sys.argv[1]
data = open(path, 'rb').read()

pe = struct.unpack_from('<I', data, 0x3c)[0]
assert data[pe:pe+4] == b'PE\x00\x00'
coff = pe + 4
machine, nsec, tds, tptr, nsym, osz, chars = struct.unpack_from('<HHIIIHH', data, coff)
opt = coff + 20
magic = struct.unpack_from('<H', data, opt)[0]
if magic == 0x20b:
    entry_rva, base_code, base_data, image_base, secalign, filealign, _, osmaj, osmin, imaj, imin, smaj, smin, _, _, sizimg, sizhdr, *_ = struct.unpack_from('<IIIIIIIIHHHHHHIIII', data, opt)
    dd_off = opt + 112
else:
    entry_rva, base_code, base_data, image_base, secalign, filealign, _, osmaj, osmin, imaj, imin, smaj, smin, _, _, sizimg, sizhdr, *_ = struct.unpack_from('<IIIIIIIIHHHHHHIIII', data, opt)
    dd_off = opt + 96

subsys = struct.unpack_from('<H', data, opt + 68)[0]
dllchars = struct.unpack_from('<H', data, opt + 70)[0]

secs = []
so = opt + osz
for i in range(nsec):
    name, vsz, va, rsz, ra = struct.unpack_from('<8sIIII', data, so + i*40)
    secs.append((name.rstrip(b'\x00').decode(errors='replace'), vsz, va, rsz, ra))

def rva2off(rva):
    for n, vsz, va, rsz, ra in secs:
        if va <= rva < va + max(vsz, rsz):
            return ra + (rva - va)
    return None

def read_cstr(off, maxlen=512):
    if off is None: return None
    e = data.find(b'\x00', off, off+maxlen)
    return data[off:e].decode(errors='replace')

ddirs = []
for i in range(16):
    rva, sz = struct.unpack_from('<II', data, dd_off + i*8)
    ddirs.append((rva, sz))

out = {'machine': hex(machine), 'subsystem': subsys, 'dll_chars': hex(dllchars),
       'entry_rva': hex(entry_rva), 'image_base': hex(image_base),
       'sections': secs, 'ddirs': [(i, hex(r), s) for i,(r,s) in enumerate(ddirs)]}

# EXPORTS (dir 0)
rva, sz = ddirs[0]
exports = []
if rva:
    eo = rva2off(rva)
    expflags, tds2, maj2, min2, namerva, base2, nf2, nn2, afn, anames, aord = struct.unpack_from('<IIHHIIIIIII', data, eo)[:11]
    dllname = read_cstr(rva2off(namerva))
    ords = struct.unpack_from('<%dI' % nf2, data, rva2off(afn))
    nptrs = struct.unpack_from('<%dI' % nn2, data, rva2off(anames))
    for i, nr in enumerate(nptrs):
        exports.append((i+base2, read_cstr(rva2off(nr)), hex(image_base+struct.unpack_from('<I', data, rva2off(afn)+4*i)[0]) if True else ''))
    # also unnamed ordinals: any ordinal index not in names
    named_ord_idx = set(struct.unpack_from('<%dH' % nn2, data, rva2off(aord)))
    unnamed = [(i+base2, hex(image_base+struct.unpack_from('<I', data, rva2off(afn)+4*i)[0])) for i in range(nf2) if i not in named_ord_idx]
    out['export_dll_name'] = dllname
    out['exports'] = exports
    out['unnamed_exports'] = unnamed

# IMPORTS (dir 1)
rva, sz = ddirs[1]
imports = {}
if rva:
    io = rva2off(rva)
    k = 0
    while True:
        oft, tds3, fc, namerva, fthunk = struct.unpack_from('<IIIII', data, io + k*20)
        if namerva == 0: break
        dll = read_cstr(rva2off(namerva))
        funcs = []
        ta = oft or fthunk
        j = 0
        while True:
            t = struct.unpack_from('<Q', data, rva2off(ta) + 8*j)[0]
            if t == 0: break
            if t & (1 << 63):
                funcs.append('ord#%d' % (t & 0xffff))
            else:
                funcs.append(read_cstr(rva2off(t & 0x7fffffff) + 2))
            j += 1
        imports[dll] = funcs
        k += 1
out['imports'] = {k: v for k, v in imports.items()}

# delay imports (dir 13)
rva, sz = ddirs[13]
delay = {}
if rva:
    doff = rva2off(rva)
    k = 0
    while True:
        attrs, dname, dmod, dit, diat, dints, dbound, unload = struct.unpack_from('<IIIIIIIII', data, doff + k*32)
        if dname == 0: break
        dll = read_cstr(rva2off(dname))
        funcs = []
        # use INT (diints) or IAT
        ta = dints or diat
        if ta and rva2off(ta):
            j = 0
            while True:
                t = struct.unpack_from('<Q', data, rva2off(ta) + 8*j)[0]
                if t == 0: break
                if t & (1 << 63):
                    funcs.append('ord#%d' % (t & 0xffff))
                else:
                    funcs.append(read_cstr(rva2off(t & 0x7fffffff) + 2))
                j += 1
        delay[dll] = funcs
        k += 1
out['delay_imports'] = delay

# debug dir (dir 6) - pdb name
rva, sz = ddirs[6]
pdbinfo = []
if rva:
    doff = rva2off(rva)
    for i in range(sz // 28):
        chars2, tds4, majv, minv, ty, ddata, dsize = struct.unpack_from('<IIHHII I'.replace(' ',''), data, doff + i*28)
        raw = rva2off(ddata)
        if ty == 2 and raw is not None:  # CODEVIEW
            sig = data[raw:raw+4]
            if sig == b'RSDS':
                guid = data[raw+4:raw+20]
                age = struct.unpack_from('<I', data, raw+20)[0]
                name = read_cstr(raw+24)
                pdbinfo.append({'type': 'CODEVIEW', 'guid': guid.hex(), 'age': age, 'pdb': name})
            else:
                pdbinfo.append({'type': sig.decode(errors='replace')})
        else:
            pdbinfo.append({'type': ty})
out['debug'] = pdbinfo

print(json.dumps(out, indent=1, ensure_ascii=False))
