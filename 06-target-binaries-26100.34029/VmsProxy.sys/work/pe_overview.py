import pefile, sys, os

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\VmsProxy.sys\VmsProxy.sys"
pe = pefile.PE(path, fast_load=True)
pe.parse_data_directories(directories=[
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_EXPORT'],
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT'],
])
name = os.path.basename(path)
print("="*70)
print(f"FILE: {name}")
print(f"SIZE: {os.path.getsize(path):,} bytes")
ep = pe.OPTIONAL_HEADER.AddressOfEntryPoint
ib = pe.OPTIONAL_HEADER.ImageBase
print(f"AddressOfEntryPoint: RVA 0x{ep:X}  (VA 0x{ib+ep:X})")
print(f"ImageBase: 0x{ib:X}  Machine: 0x{pe.FILE_HEADER.Machine:X}")
cs = pe.OPTIONAL_HEADER.CheckSum
print(f"TimeDateStamp: 0x{pe.FILE_HEADER.TimeDateStamp:X}  CheckSum: 0x{cs:X}")

# full import table, no truncation
if hasattr(pe, 'DIRECTORY_ENTRY_IMPORT'):
    print("\n--- IMPORTS (full) ---")
    for d in pe.DIRECTORY_ENTRY_IMPORT:
        dll = d.dll.decode(errors='replace')
        funcs = [i.name.decode(errors='replace') if i.name else f"ord_{i.ordinal}" for i in d.imports]
        print(f"  {dll}  ({len(funcs)}):")
        for f in funcs:
            print(f"      {f}")
else:
    print("\n--- IMPORTS: none ---")

if hasattr(pe, 'DIRECTORY_ENTRY_EXPORT'):
    exps = pe.DIRECTORY_ENTRY_EXPORT.symbols
    print(f"\n--- EXPORTS ({len(exps)}) ---")
    for e in exps:
        nm = e.name.decode(errors='replace') if e.name else f"ord_{e.ordinal}"
        print(f"  RVA 0x{e.address:X}  {nm}")
else:
    print("\n--- EXPORTS: none ---")

print("\n--- SECTIONS ---")
for s in pe.sections:
    print(f"  {s.Name.decode(errors='replace').rstrip(chr(0)):10s} VA=0x{s.VirtualAddress:X} VSize=0x{s.Misc_VirtualSize:X} Raw=0x{s.SizeOfRawData:X} Char=0x{s.Characteristics:X}")
pe.close()
