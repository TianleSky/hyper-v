import pefile, sys, struct

path = sys.argv[1]
pe = pefile.PE(path, fast_load=True)
ib = pe.OPTIONAL_HEADER.ImageBase
data = pe.get_memory_mapped_image()

def rva2off(rva):
    for s in pe.sections:
        if s.VirtualAddress <= rva < s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData):
            return rva - s.VirtualAddress + s.PointerToRawData
    return None

def u16(off): return struct.unpack_from('<H', data, off)[0]
def u32(off): return struct.unpack_from('<I', data, off)[0]
def ptr(off): return struct.unpack_from('<Q', data, off)[0]

print("=== ushort array at 0x4B9A (FmtStringOffset candidates), up to 0x4BE2 ===")
off = 0x4B9A
vals = []
while off < 0x4BE2:
    vals.append(u16(off)); off += 2
print(f"  count={len(vals)}  values={[hex(v) for v in vals]}")

print("\n=== raw bytes 0x4B70-0x4C40 ===")
for base in range(0x4B70, 0x4C40, 16):
    chunk = data[base:base+16]
    print(f"  0x{ib+base:X}: {chunk.hex(' ')}")

print("\n=== raw bytes 0x50C0-0x5180 ===")
for base in range(0x50C0, 0x5180, 16):
    chunk = data[base:base+16]
    print(f"  0x{ib+base:X}: {chunk.hex(' ')}")

print("\n=== NDR64 proc format blocks (headers) ===")
blocks = [0x4150, 0x41D0, 0x4290, 0x43E0, 0x4530, 0x45B0, 0x4620, 0x46C8, 0x46F0, 0x4740, 0x4798]
for b in sorted(set(blocks)):
    o = b
    fc = u16(o); flags = u16(o+2)
    d1 = u32(o+4); d2 = u32(o+8); d3 = u32(o+12); d4 = u32(o+16)
    print(f"  block 0x{ib+b:X}: FormatCode=0x{fc:X} Flags=0x{flags:X} d1(off?)=0x{d1:X} d2(stack?)=0x{d2:X} d3=0x{d3:X} d4=0x{d4:X}")
    print(f"    raw64: {data[o:o+32].hex(' ')}")

print("\n=== who points at 0x4300 (proc fmt table) / 0x4478 / 0x4498 / 0x44C0 / 0x44D8? ===")
targets = {0x4300: 'NDR64ProcFmtTable?', 0x4478:'?', 0x4498:'?', 0x44C0:'?', 0x44D8:'?',
           0x4120:'ProxyServerInfo', 0x4250:'StubServerInfo', 0x4110:'ProxyVtblList',
           0x43D0:'StubVtblList', 0x4448:'ProxyVtbl', 0x4500:'StubVtbl', 0x40C0:'ProxyFileInfo',
           0x40A8:'gProxyFileList', 0x4010:'MIDL_STUB_DESC', 0x4460:'NDR20syntaxid',
           0x44B0:'InterfaceSyntaxId', 0x4B88:'_RpcTransferSyntax_2_0', 0x50C8:'_NDR64_RpcTransferSyntax_1_0',
           0x5128:'IID_IVmsManagementEvents', 0x4BE2:'ProcString?', 0x4B9A:'OffsetTable?'}
found = {}
for off2 in range(0x4000, 0x6740, 8):
    q = ptr(off2)
    if q - ib in targets:
        found.setdefault(q - ib, []).append(off2)
for t, nm in targets.items():
    if t in found:
        for src in found[t]:
            print(f"  [0x{ib+t:X} {nm}]  <- referenced at .rdata/.data 0x{ib+src:X}")

print("\n=== full .data dump (nonzero) 0x6000-0x6740 ===")
off = 0x6000
while off < 0x6740:
    q = ptr(off)
    if q != 0:
        line = f"  0x{ib+off:X}: 0x{q:016X}"
        if ib <= q < ib + len(data):
            line += f"  -> 0x{q:X}"
        print(line)
    off += 8
