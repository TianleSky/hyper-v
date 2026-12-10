import pefile, sys, struct

path = sys.argv[1]
pe = pefile.PE(path, fast_load=True)
ib = pe.OPTIONAL_HEADER.ImageBase
data = pe.get_memory_mapped_image()

def rva2off(rva):
    for s in pe.sections:
        if s.VirtualAddress <= rva < s.VirtualAddress + s.SizeOfRawData:
            return rva - s.VirtualAddress + s.PointerToRawData
    return None

# raw byte dumps of export thunks
for rva, ln, nm in [(0x1F40, 0x50, 'DllGetClassObject'), (0x1FC0, 0x40, 'DllRegisterServer'),
                    (0x2000, 0x40, 'DllUnregisterServer'), (0x2040, 0x28, 'GetProxyDllInfo'),
                    (0x1F20, 0x14, 'DllCanUnloadNow')]:
    off = rva2off(rva)
    print(f"=== {nm} RVA 0x{rva:X} raw ===")
    for i in range(0, ln, 16):
        print(f"  0x{ib+rva+i:X}: {data[off+i:off+i+16].hex(' ')}")

# data directories
print("\n=== data directories ===")
for i, d in enumerate(pe.OPTIONAL_HEADER.DATA_DIRECTORY):
    if d.VirtualAddress or d.Size:
        print(f"  [{i}] {d.name} VA=0x{d.VirtualAddress:X} Size=0x{d.Size:X}")

# TLS?
if hasattr(pe, 'DIRECTORY_ENTRY_TLS'):
    print("  TLS directory present:")
    t = pe.DIRECTORY_ENTRY_TLS.struct
    print(f"    CallbacksVA=0x{t.AddressOfCallBacks:X}")

# pdata runtime function count
off = rva2off(0x7000)
n = 0
while off is not None and n < 200:
    b, e, u = struct.unpack_from('<III', data, off)
    if b == 0: break
    n += 1
    off += 12
print(f"\n=== .pdata RUNTIME_FUNCTION count: {n} ===")
off = rva2off(0x7000)
for i in range(n):
    b, e, u = struct.unpack_from('<III', data, off + i*12)
    print(f"  func 0x{ib+b:X} - 0x{ib+e:X}  unwind RVA 0x{u:X}")
