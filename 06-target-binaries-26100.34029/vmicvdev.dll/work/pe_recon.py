import struct, sys, os, re

path = sys.argv[1]
data = open(path, 'rb').read()

def u16(o): return struct.unpack_from('<H', data, o)[0]
def u32(o): return struct.unpack_from('<I', data, o)[0]

e_lfanew = u32(0x3c)
assert data[e_lfanew:e_lfanew+4] == b'PE\0\0'
coff = e_lfanew + 4
machine = u16(coff)
nsec = u16(coff+2)
opt_off = coff + 20
opt_size = u16(coff+16)
magic = u16(opt_off)
print(f"Machine: 0x{machine:x}  ({'x64' if machine==0x8664 else 'arm64' if machine==0xaa64 else 'x86' if machine==0x14c else '?'})")
print(f"Magic: 0x{magic:x} ({'PE32+' if magic==0x20b else 'PE32'})")
subsys = u16(opt_off + 68 if magic==0x20b else opt_off + 68)
print(f"Subsystem: {subsys} (2=GUI 3=CUI 5=OS2? 6=?)")
ep_rva = u32(opt_off + 16)
imgbase = u32(opt_off + 28 if magic==0x20b else opt_off+28)
print(f"AddressOfEntryPoint: 0x{ep_rva:x}  ImageBase: 0x{imgbase:x}")

# data directories
numdd_off = opt_off + (108 if magic==0x20b else 96)
numdd = u32(numdd_off)
dd_off = numdd_off + 4
names = ['Export','Import','Resource','Exception','Certificate','BaseReloc','Debug','Arch','GlobalPtr','TLS','LoadConfig','BoundImport','IAT','DelayImport','CLR','Reserved']
dirs = {}
for i in range(min(numdd,16)):
    rva, sz = u32(dd_off + i*8), u32(dd_off + i*8 + 4)
    dirs[names[i]] = (rva, sz)

# section table
sec_off = opt_off + opt_size
secs = []
for i in range(nsec):
    o = sec_off + i*40
    nm = data[o:o+8].rstrip(b'\0').decode('ascii', 'replace')
    vs, va, rs, rp = u32(o+8), u32(o+12), u32(o+16), u32(o+20)
    chars = u32(o+36)
    secs.append((nm, va, vs, rp, rs, chars))
    print(f"  section {nm:8s} va=0x{va:06x} vs=0x{vs:06x} raw=0x{rp:06x} chars=0x{chars:x}")

def rva2off(rva):
    for nm, va, vs, rp, rs, ch in secs:
        if va <= rva < va + max(vs, rs):
            return rp + (rva - va)
    return None

# Debug dir -> PDB path
rva, sz = dirs['Debug']
if rva:
    off = rva2off(rva)
    cnt = sz // 28
    for i in range(cnt):
        o = off + i*28
        typ = u32(o+12)
        ptr = u32(o+20)
        if typ == 2:  # codeview
            cv = data[ptr:ptr+64]
            if cv[:4] == b'RSDS':
                pdb = cv[24:].split(b'\0')[0].decode('utf-8', 'replace')
                guid = cv[4:20].hex()
                print(f"PDB (RSDS): {pdb}  GUID+age: {guid}")

# Exports
rva, sz = dirs['Export']
if rva:
    off = rva2off(rva)
    print(f"\n=== EXPORTS (dir RVA=0x{rva:x} size=0x{sz:x}) ===")
    chars, tds, maj, mnr = u32(off), u32(off+4), u16(off+8), u16(off+10)
    nameRva = u32(off+12)
    ord_base = u32(off+16)
    nfuncs = u32(off+20)
    nnames = u32(off+24)
    aAddr = u32(off+28)
    aNames = u32(off+32)
    aOrds = u32(off+36)
    modname = data[rva2off(nameRva):].split(b'\0')[0].decode('ascii','replace') if rva2off(nameRva) else '?'
    print(f"  ModuleName={modname} Base={ord_base} NumberOfFunctions={nfuncs} NumberOfNames={nnames}")
    eat = [u32(rva2off(aAddr) + i*4) for i in range(nfuncs)]
    print(f"  EAT raw: {[hex(x) for x in eat]}")
    for i in range(nnames):
        no = rva2off(aNames + i*4)
        name_rva = u32(no)
        nm = data[rva2off(name_rva):].split(b'\0')[0].decode('ascii','replace')
        ordv = u16(rva2off(aOrds + i*2))
        frva = eat[ordv] if ordv < nfuncs else -1
        o = rva2off(frva)
        if o is not None and rva <= frva < rva + sz:
            fwd = data[o:].split(b'\0')[0].decode('ascii','replace')
            print(f"  [{ord_base+ordv}] {nm}  FORWARDER -> {fwd}")
        else:
            print(f"  [{ord_base+ordv}] {nm}  RVA=0x{frva:x}")

# Imports
rva, sz = dirs['Import']
print("\n=== IMPORTS ===")
if rva:
    off = rva2off(rva)
    while True:
        oft, ts, fw, nameRva, aIAT = struct.unpack_from('<IIIII', data, off)
        if nameRva == 0: break
        dll = data[rva2off(nameRva):].split(b'\0')[0].decode('ascii','replace')
        funcs = []
        po = rva2off(oft if oft else aIAT)
        if po:
            while True:
                try:
                    t = u32(po)
                except Exception:
                    break
                if t == 0: break
                if t & 0x80000000:
                    funcs.append(f"#ordinal{t & 0x7fffffff}")
                else:
                    fo = rva2off(t)
                    if fo is None:
                        funcs.append(f"?rva0x{t:x}"); break
                    funcs.append(data[fo+2:].split(b'\0')[0].decode('ascii','replace'))
                po += 4
        print(f"  {dll}  ({len(funcs)} funcs): {', '.join(funcs[:40])}")
        off += 20

# Delay imports
rva, sz = dirs.get('DelayImport', (0,0))
if rva:
    print("\n=== DELAY IMPORTS ===")
    off = rva2off(rva)
    is64 = (magic == 0x20b)
    while True:
        attrs, hn, ts, nameRva, pIAT, pIATcopy, pBound, pUnload = struct.unpack_from('<IIIIIIII', data, off)
        if nameRva == 0: break
        dll = data[rva2off(nameRva):].split(b'\0')[0].decode('ascii','replace')
        funcs = []
        po = rva2off(pIATcopy if pIATcopy else pIAT)
        if po:
            step = 8 if is64 else 4
            while True:
                t = u64 = struct.unpack_from('<Q', data, po)[0] if is64 else u32(po)
                if t == 0: break
                lo = t & 0x7fffffff
                if t & (0x8000000000000000 if is64 else 0x80000000):
                    funcs.append(f"#ordinal{lo}")
                else:
                    fo = rva2off(lo)
                    if fo: funcs.append(data[fo+2:].split(b'\0')[0].decode('ascii','replace'))
                    else: funcs.append(f"?rva0x{lo:x}")
                po += step
        print(f"  {dll}  ({len(funcs)} funcs): {', '.join(funcs[:60])}")
        off += 32

# Version resource
def walk_res(off, base, path, depth=0):
    ch_id, ts = u16(off), u16(off+2)
    n_named, n_id = u16(off+12), u16(off+14)
    for i in range(n_named + n_id):
        e = off + 16 + i*8
        nm_rva, of_rva = u32(e), u32(e+4)
        nm = ''
        if nm_rva & 0x80000000:
            p = base + (nm_rva & 0x7fffffff)
            ln = u16(p); nm = data[p+2:p+2+ln*2].decode('utf-16le','replace')
        else:
            nm = str(nm_rva)
        if of_rva & 0x80000000:
            walk_res(base + (of_rva & 0x7fffffff), base, path + '/' + nm, depth+1)
        else:
            p = base + of_rva
            print(f"  RES {path}/{nm} raw=0x{p:x}")
            if nm.lower() == '1' and 'version' in path.lower():
                vs = u16(p), u16(p+2)
                ln = u16(p)  # value length in bytes
                blob = data[p:p+max(ln, 0x400)*2]
                txt = blob.decode('utf-16le', 'replace')
                for key in ['FileDescription','ProductName','CompanyName','FileVersion','ProductVersion','OriginalFilename','InternalName']:
                    m2 = re.search(re.escape(key) + r'\x00+\x00*([^\x00][^\x00]*)', txt)
                    # simpler: find key then skip to next utf16 word
                    idx = txt.find(key)
                    if idx >= 0:
                        rest = txt[idx+len(key):]
                        m3 = re.match(r'[\x00 ]*([ -~\x00]*?)[\x00]', rest)
                        val = rest.lstrip('\x00 ').split('\x00')[0] if rest else ''
                        print(f"    {key}: {val}")
    return

rva, szr = dirs['Resource']
if rva:
    print("\n=== RESOURCES ===")
    try:
        walk_res(rva2off(rva), rva2off(rva), '')
    except Exception as ex:
        print("  res parse err:", ex)

# Strings: interesting keywords (ascii + utf16le)
print("\n=== INTERESTING STRINGS ===")
pat = re.compile(rb'[\x20-\x7e]{6,}')
found = []
for m in pat.finditer(data):
    s = m.group().decode('ascii', 'replace')
    found.append((m.start(), s))
# utf16
pat16 = re.compile(rb'(?:[\x20-\x7e]\x00){6,}')
for m in pat16.finditer(data):
    s = m.group().decode('utf-16le', 'replace')
    found.append((m.start(), s + '  <UTF16>'))

kw = ['vmic','vdev','vmbus','VMBus','guid','GUID','{','}','svchost','Service','service','RpcServer','RegisterClass','ClassObject','DllMain','Channel','channel','heartbe','Heartbe','KVP','kvp','TimeSync','shutdown','Shutdown','Vss','vss','CopyFile','Iid','IID','CLSID','clsid','hvsocket','HyperV','Hyper-V','Microsoft.','Microsoft\\','Guest','guest','IOCTL','DeviceIoControl','AlpcPort','LPC','\\Registry','SYSTEM\\','Software\\','SOFTWARE\\','machine.config','vmms','vmcompute','wmi','Wmi','WMI','ETW','Trace','dll','.exe','.sys','.pdb']
seen = set()
out = []
for off_, s in found:
    for k in kw:
        if k in s and s not in seen:
            seen.add(s)
            out.append((off_, s))
            break
for off_, s in out[:200]:
    print(f"  0x{off_:07x}  {s[:150]}")
print(f"  ... ({len(out)} hits total, showed {min(200,len(out))})")
