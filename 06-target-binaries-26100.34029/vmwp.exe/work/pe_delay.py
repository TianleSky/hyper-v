import pefile, sys

pe = pefile.PE(sys.argv[1], fast_load=True)
pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT']])
if hasattr(pe, "DIRECTORY_ENTRY_DELAY_IMPORT"):
    for d in pe.DIRECTORY_ENTRY_DELAY_IMPORT:
        print("DELAYED DLL:", d.dll.decode())
        for i in d.imports:
            n = i.name.decode() if i.name else "#%d" % i.ordinal
            print("   ", n)
else:
    print("no delay imports")
