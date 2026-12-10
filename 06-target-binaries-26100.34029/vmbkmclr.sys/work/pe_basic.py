import pefile, sys

path = sys.argv[1]
pe = pefile.PE(path, fast_load=True)
pe.parse_data_directories(directories=[
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_EXPORT'],
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT'],
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_TLS'],
])
print("== Machine:", hex(pe.FILE_HEADER.Machine), " Char:", hex(pe.FILE_HEADER.Characteristics))
print("== EP RVA:", hex(pe.OPTIONAL_HEADER.AddressOfEntryPoint), " ImageBase:", hex(pe.OPTIONAL_HEADER.ImageBase))
print("== Subsystem:", pe.OPTIONAL_HEADER.Subsystem)

print("\n== EXPORTS (%d) ==" % 0)
if hasattr(pe, 'DIRECTORY_ENTRY_EXPORT'):
    exps = pe.DIRECTORY_ENTRY_EXPORT.symbols
    print("count:", len(exps))
    for e in exps:
        name = e.name.decode() if e.name else "(ord %d)" % e.ordinal
        print("  %s  rva=0x%x" % (name, e.address))
else:
    print("NONE")

print("\n== IMPORTS ==")
if hasattr(pe, 'DIRECTORY_ENTRY_IMPORT'):
    for d in pe.DIRECTORY_ENTRY_IMPORT:
        print(" -- %s (%d)" % (d.dll.decode(), len(d.imports)))
        for imp in d.imports:
            n = imp.name.decode() if imp.name else "ord#%d" % imp.ordinal
            print("    %s  IAT=0x%x" % (n, imp.address))
else:
    print("NONE")
