import pefile, sys

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmbusvdev.dll\work\vmbusvdev_copy.dll"
pe = pefile.PE(path)

print("=== BASIC ===")
print("Machine:", hex(pe.FILE_HEADER.Machine))
print("Characteristics:", hex(pe.FILE_HEADER.Characteristics))
print("Subsystem:", pe.OPTIONAL_HEADER.Subsystem)
print("ImageBase:", hex(pe.OPTIONAL_HEADER.ImageBase))
print("AddressOfEntryPoint:", hex(pe.OPTIONAL_HEADER.AddressOfEntryPoint))
print("EntryPoint VA:", hex(pe.OPTIONAL_HEADER.ImageBase + pe.OPTIONAL_HEADER.AddressOfEntryPoint))

print("\n=== SECTIONS ===")
for s in pe.sections:
    print(f"{s.Name.decode().rstrip(chr(0)):8s} VA={hex(s.VirtualAddress):12s} VSz={hex(s.Misc_VirtualSize if hasattr(s.Misc,'VirtualSize') else s.Misc):10s} RawSz={hex(s.SizeOfRawData)}")

print("\n=== EXPORTS ===")
if hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
    for exp in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        print(f"  ord={exp.ordinal:5d} rva={hex(exp.address):10s} name={exp.name.decode() if exp.name else '(none)'}")
else:
    print("  (none)")

print("\n=== IMPORTS ===")
if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
    for entry in pe.DIRECTORY_ENTRY_IMPORT:
        print(f"  [{entry.dll.decode()}]")
        for imp in entry.imports:
            nm = imp.name.decode() if imp.name else f"ord{imp.ordinal}"
            print(f"    {nm}")
else:
    print("  (none)")

print("\n=== DEBUG (PDB path) ===")
if hasattr(pe, "DIRECTORY_ENTRY_DEBUG"):
    for d in pe.DIRECTORY_ENTRY_DEBUG:
        if d.entry and hasattr(d.entry, "PdbFileName"):
            print(" ", d.entry.PdbFileName)
else:
    print("  (none)")
