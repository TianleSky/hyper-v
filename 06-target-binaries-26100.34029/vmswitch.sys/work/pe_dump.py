import pefile, sys

path = sys.argv[1]
pe = pefile.PE(path, fast_load=False)
print("ImageBase: 0x%X" % pe.OPTIONAL_HEADER.ImageBase)
print("EntryPoint(RVA): 0x%X" % pe.OPTIONAL_HEADER.AddressOfEntryPoint)
print("Machine: 0x%X" % pe.FILE_HEADER.Machine)
print("Subsystem: %d" % pe.OPTIONAL_HEADER.Subsystem)
print("TimeDateStamp: 0x%X" % pe.FILE_HEADER.TimeDateStamp)

if hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
    print("\n=== EXPORTS (%d) ===" % len(pe.DIRECTORY_ENTRY_EXPORT.symbols))
    for s in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        print("0x%08X  %s  (ord=%d)" % (s.address, s.name.decode() if s.name else "?", s.ordinal))
else:
    print("\n=== EXPORTS: NONE (no export directory) ===")

print("\n=== IMPORTS ===")
for d in pe.DIRECTORY_ENTRY_IMPORT:
    print("\n[%s] (%d)" % (d.dll.decode(), len(d.imports)))
    for imp in d.imports:
        nm = imp.name.decode() if imp.name else "ord#%d" % imp.ordinal
        print("  %s + 0x%X  %s" % (d.dll.decode().lower(), imp.address - pe.OPTIONAL_HEADER.ImageBase, nm))
