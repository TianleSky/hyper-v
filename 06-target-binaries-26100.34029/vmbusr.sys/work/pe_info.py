import pefile, sys

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmbusr.sys\vmbusr.sys"
pe = pefile.PE(path, fast_load=True)
pe.parse_data_directories(directories=[
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT'],
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_EXPORT'],
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT'],
])

print("Machine: 0x%x" % pe.FILE_HEADER.Machine)
print("EP RVA: 0x%x  VA: 0x%x" % (pe.OPTIONAL_HEADER.AddressOfEntryPoint,
      pe.OPTIONAL_HEADER.ImageBase + pe.OPTIONAL_HEADER.AddressOfEntryPoint))
print("ImageBase: 0x%x" % pe.OPTIONAL_HEADER.ImageBase)
print("Subsystem: %d" % pe.OPTIONAL_HEADER.Subsystem)
print()
print("=== EXPORTS ===")
if hasattr(pe, 'DIRECTORY_ENTRY_EXPORT'):
    for exp in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        name = exp.name.decode() if exp.name else "(ordinal %d)" % exp.ordinal
        print("  0x%08x  %s" % (exp.address, name))
else:
    print("  (none)")
print()
print("=== IMPORTS ===")
if hasattr(pe, 'DIRECTORY_ENTRY_IMPORT'):
    for entry in pe.DIRECTORY_ENTRY_IMPORT:
        print("  -- %s (%d)" % (entry.dll.decode(), len(entry.imports)))
        for imp in entry.imports:
            name = imp.name.decode() if imp.name else "#%d" % imp.ordinal
            print("      %s  (IAT 0x%x)" % (name, imp.address - pe.OPTIONAL_HEADER.ImageBase))
else:
    print("  (none)")
print()
print("=== DELAY IMPORTS ===")
if hasattr(pe, 'DIRECTORY_ENTRY_DELAY_IMPORT'):
    for entry in pe.DIRECTORY_ENTRY_DELAY_IMPORT:
        print("  -- %s (%d)" % (entry.dll.decode(), len(entry.imports)))
        for imp in entry.imports:
            name = imp.name.decode() if imp.name else "#%d" % imp.ordinal
            print("      %s" % name)
else:
    print("  (none)")
