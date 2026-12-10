import pefile, struct, sys

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\VmsProxy.sys\VmsProxy.sys"
pe = pefile.PE(path, fast_load=True)
ib = pe.OPTIONAL_HEADER.ImageBase

def rva_to_off(rva):
    for s in pe.sections:
        if s.VirtualAddress <= rva < s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData):
            return s.PointerToRawData + (rva - s.VirtualAddress)
    return None

data = open(path, 'rb').read()

# find .pdata
pdata_off = None
pdata_rva = None
pdata_size = None
for s in pe.sections:
    if s.Name.decode().rstrip('\x00') == '.pdata':
        pdata_off = s.PointerToRawData
        pdata_rva = s.VirtualAddress
        pdata_size = s.Misc_VirtualSize

n = pdata_size // 12
print(f".pdata @ RVA 0x{pdata_rva:X}, {n} RUNTIME_FUNCTION entries")
ranges = []
for i in range(n):
    b, e, u = struct.unpack_from('<III', data, pdata_off + i*12)
    ranges.append((b, e))

# fothk raw content
for s in pe.sections:
    nm = s.Name.decode().rstrip('\x00')
    if nm == 'fothk':
        raw = s.get_data()
        print(f"\nfothk: VA 0x{ib+s.VirtualAddress:X} VSize 0x{s.Misc_VirtualSize:X}")
        print("non-zero bytes in fothk:", sum(1 for b in raw if b != 0))
        # any .pdata ranges inside fothk?
        inside = [r for r in ranges if s.VirtualAddress <= r[0] < s.VirtualAddress + s.Misc_VirtualSize]
        print("pdata entries starting inside fothk:", [(hex(a), hex(b)) for a, b in inside])
        print("first 64 bytes:", raw[:64].hex())

# gaps: code ranges not covered by pdata between .text start and INIT end
starts = sorted(ranges)
print(f"\nAll pdata ranges ({len(starts)}):")
for b, e in starts:
    print(f"  RVA 0x{b:X} - 0x{e:X}  VA 0x{ib+b:X}")

# check coverage gaps in executable sections
exec_secs = [s for s in pe.sections if s.Characteristics & 0x20000000 and not (s.Characteristics & 0x40000000)]
print("\nExecutable sections:", [s.Name.decode().rstrip(chr(0)) for s in exec_secs])
covered = set()
for b, e in starts:
    for i in range(b, e):
        covered.add(i & ~0xFFF)  # page granularity summary
for s in exec_secs:
    lo = s.VirtualAddress
    hi = s.VirtualAddress + s.Misc_VirtualSize
    pages_with_func = set()
    for b, e in starts:
        if b >= lo and b < hi:
            pages_with_func.add((b - lo) // 0x1000)
    total_pages = (hi - lo + 0xFFF) // 0x1000
    print(f"  {s.Name.decode().rstrip(chr(0))}: pages with functions {len(pages_with_func)}/{total_pages}")
