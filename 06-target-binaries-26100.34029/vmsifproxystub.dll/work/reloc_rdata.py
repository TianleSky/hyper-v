import pefile, sys, struct

path = sys.argv[1]
pe = pefile.PE(path, fast_load=True)
pe.parse_data_directories(directories=[
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_EXPORT'],
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_BASERELOC'],
])
ib = pe.OPTIONAL_HEADER.ImageBase
data = pe.get_memory_mapped_image()

# ---- parse .reloc: which addresses carry relocations (= contain image pointers) ----
print("===== .reloc relocation targets (RVA, value) =====")
relocs = {}
for entry in pe.DIRECTORY_ENTRY_BASERELOC:
    rva = entry.struct.VirtualAddress
    for e in entry.entries:
        if e.type == 0: continue
        relocs[e.rva] = (e.type, data[e.rva:e.rva+8])

cnt = 0
for rva in sorted(relocs):
    t, raw = relocs[rva]
    val8 = struct.unpack_from('<Q', data, rva & ~7)[0] if (rva & 7) == 0 else None
    q = struct.unpack_from('<Q', data, rva)[0] if (rva % 8 == 0) and (rva+8 <= len(data)) else None
    cnt += 1
    print(f"  RVA 0x{rva:X}  VA 0x{ib+rva:X}  type={t}  QW=0x{q:X}" if q is not None else f"  RVA 0x{rva:X} type={t}")
print(f"  TOTAL relocs: {cnt}")

# ---- full .rdata dump, annotated, 0x4000-0x4800 ----
def qw(off):
    return struct.unpack_from('<Q', data, off)[0]

def symname(va):
    for lo, hi, nm in [
        (0x1800040C0,0x1800040C0,'vmsmanagementevents_ProxyFileInfo'),
        (0x180004110,0x180004110,'ProxyVtblList'),
        (0x180004118,0x180004118,'ProxyVtblList.end?'),
        (0x180004120,0x180004148,'fmt-str region A'),
        (0x1800043D0,0x1800043D0,'StubVtblList'),
        (0x1800043D8,0x1800043D8,'StubVtblList.end?'),
        (0x180004448,0x180004448,'IVmsManagementEventsProxyVtbl'),
        (0x180004500,0x180004500,'IVmsManagementEventsStubVtbl'),
        (0x180004B88,0x180004B88,'_RpcTransferSyntax_2_0'),
        (0x1800050C8,0x1800050C8,'_NDR64_RpcTransferSyntax_1_0'),
        (0x180005128,0x180005128,'IID_IVmsManagementEvents'),
        (0x180004000,0x180004008,'MIDL_STUB_DESC?'),
    ]:
        if lo <= va < hi or va == lo:
            return f" [{nm}]"
    return ""

print("\n===== .rdata qword dump 0x4000-0x4820 =====")
off = 0x4000
while off < 0x4820:
    q = qw(off)
    line = f"  0x{ib+off:X}: 0x{q:016X}"
    if ib <= q < ib + len(data):
        line += f"  -> VA 0x{q:X} (RVA 0x{q-ib:X})" + symname(q)
    elif q != 0:
        line += f"   rawbytes: {data[off:off+8].hex(' ')}"
    print(line)
    off += 8

print("\n===== .rdata qword dump 0x4820-0x5000 (nonzero only) =====")
off = 0x4820
while off < 0x5000:
    q = qw(off)
    if q != 0:
        line = f"  0x{ib+off:X}: 0x{q:016X}"
        if ib <= q < ib + len(data):
            line += f"  -> VA 0x{q:X} (RVA 0x{q-ib:X})" + symname(q)
        else:
            line += f"   raw: {data[off:off+16].hex(' ')}"
        print(line)
    off += 8

print("\n===== .rdata qword dump 0x5000-0x5180 =====")
off = 0x5000
while off < 0x5180:
    q = qw(off)
    line = f"  0x{ib+off:X}: 0x{q:016X}"
    if ib <= q < ib + len(data):
        line += f"  -> VA 0x{q:X} (RVA 0x{q-ib:X})" + symname(q)
    elif q != 0:
        line += f"   raw: {data[off:off+16].hex(' ')}"
    print(line)
    off += 8
