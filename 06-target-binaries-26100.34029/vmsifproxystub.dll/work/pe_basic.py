import pefile, sys, os

def analyze(path):
    pe = pefile.PE(path, fast_load=True)
    pe.parse_data_directories(directories=[
        pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_EXPORT'],
        pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT'],
        pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT'],
        pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_DEBUG'],
        pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_COM_DESCRIPTOR'],
    ])
    name = os.path.basename(path)
    print("="*70)
    print(f"FILE: {name}")
    print(f"SIZE: {os.path.getsize(path):,} bytes")
    ep = pe.OPTIONAL_HEADER.AddressOfEntryPoint
    ib = pe.OPTIONAL_HEADER.ImageBase
    print(f"PE EntryPoint: RVA 0x{ep:X}  (VA 0x{ib+ep:X})")
    print(f"ImageBase: 0x{ib:X}  Machine: 0x{pe.FILE_HEADER.Machine:X}  Subsystem: {pe.OPTIONAL_HEADER.Subsystem}")
    try:
        # linker / debug info
        for dbg in getattr(pe, 'DIRECTORY_ENTRY_DEBUG', []):
            if dbg.struct.Type == 2:  # CODEVIEW
                print("PDB:", dbg.entry.PdbFileName)
    except Exception as e:
        print("debug parse err:", e)

    print("\n--- Sections ---")
    for s in pe.sections:
        nm = s.Name.decode(errors='replace').rstrip(chr(0))
        print(f"  {nm:10s} VA=0x{s.VirtualAddress:X} VSize=0x{s.Misc_VirtualSize:X} Raw=0x{s.SizeOfRawData:X} char=0x{s.Characteristics:X}")

    if hasattr(pe, 'DIRECTORY_ENTRY_EXPORT'):
        exps = pe.DIRECTORY_ENTRY_EXPORT.symbols
        dl = pe.DIRECTORY_ENTRY_EXPORT.name.decode(errors='replace') if pe.DIRECTORY_ENTRY_EXPORT.name else '?'
        print(f"\n--- Exports ({len(exps)}) dllname={dl} ---")
        for e in exps:
            nm = e.name.decode(errors='replace') if e.name else f"ord_{e.ordinal}"
            print(f"  RVA 0x{e.address:X}  VA 0x{ib+e.address:X}  {nm}  (ord {e.ordinal})")
    else:
        print("\n--- Exports: NONE ---")

    if hasattr(pe, 'DIRECTORY_ENTRY_IMPORT'):
        print("\n--- Imports ---")
        for d in pe.DIRECTORY_ENTRY_IMPORT:
            dll = d.dll.decode(errors='replace')
            funcs = [i.name.decode(errors='replace') if i.name else f"ord_{i.ordinal}" for i in d.imports]
            print(f"  {dll}  ({len(funcs)})")
            for f in funcs:
                print(f"      {f}")
    else:
        print("\n--- Imports: NONE ---")

    if hasattr(pe, 'DIRECTORY_ENTRY_DELAY_IMPORT'):
        print("\n--- Delay Imports ---")
        for d in pe.DIRECTORY_ENTRY_DELAY_IMPORT:
            dll = d.dll.decode(errors='replace')
            funcs = [i.name.decode(errors='replace') if i.name else f"ord_{i.ordinal}" for i in d.imports]
            print(f"  {dll}  ({len(funcs)})")
            for f in funcs:
                print(f"      {f}")

    pe.close()

for p in sys.argv[1:]:
    try:
        analyze(p)
    except Exception as e:
        print(f"[FAIL] {p}: {e}")
