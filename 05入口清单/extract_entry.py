import pefile, sys, os

def analyze(path):
    pe = pefile.PE(path, fast_load=True)
    pe.parse_data_directories(directories=[
        pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_EXPORT'],
        pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT'],
    ])
    name = os.path.basename(path)
    print("="*70)
    print(f"文件: {name}")
    print(f"大小: {os.path.getsize(path):,} 字节")
    ep = pe.OPTIONAL_HEADER.AddressOfEntryPoint
    ib = pe.OPTIONAL_HEADER.ImageBase
    print(f"PE 入口点 (DriverEntry): RVA 0x{ep:X}  (VA 0x{ib+ep:X})")
    print(f"ImageBase: 0x{ib:X}   机器: 0x{pe.FILE_HEADER.Machine:X}")

    print(f"\n--- 节区 ---")
    for s in pe.sections:
        print(f"  {s.Name.decode(errors='replace').rstrip(chr(0)):10s} "
              f"VA=0x{s.VirtualAddress:X} VSize=0x{s.Misc_VirtualSize:X} "
              f"Raw=0x{s.SizeOfRawData:X} 特征=0x{s.Characteristics:X}")

    if hasattr(pe, 'DIRECTORY_ENTRY_EXPORT'):
        exps = pe.DIRECTORY_ENTRY_EXPORT.symbols
        print(f"\n--- 导出函数 ({len(exps)} 个) ---")
        for e in exps[:60]:
            nm = e.name.decode(errors='replace') if e.name else f"ord_{e.ordinal}"
            print(f"  0x{e.address:X}  {nm}")
    else:
        print(f"\n--- 导出函数: 无 ---")

    if hasattr(pe, 'DIRECTORY_ENTRY_IMPORT'):
        print(f"\n--- 导入库 ---")
        for d in pe.DIRECTORY_ENTRY_IMPORT:
            dll = d.dll.decode(errors='replace')
            funcs = [i.name.decode(errors='replace') if i.name else f"ord_{i.ordinal}" for i in d.imports]
            print(f"  {dll}  ({len(funcs)} 个)")
            for f in funcs[:12]:
                print(f"      {f}")
            if len(funcs) > 12:
                print(f"      ... 另 {len(funcs)-12} 个")
    pe.close()

for p in sys.argv[1:]:
    try:
        analyze(p)
    except Exception as e:
        print(f"[失败] {p}: {e}")
