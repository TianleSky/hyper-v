import pefile, sys

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmbus.sys\vmbus.sys"
pe = pefile.PE(path)
print("Machine:", hex(pe.FILE_HEADER.Machine))
print("Subsystem:", pe.OPTIONAL_HEADER.Subsystem)
print("EntryPoint RVA:", hex(pe.OPTIONAL_HEADER.AddressOfEntryPoint))
ib = pe.OPTIONAL_HEADER.ImageBase
print("ImageBase:", hex(ib))
print("Sections:")
for s in pe.sections:
    print("  %-8s VA=%08x VS=%08x Raw=%08x" % (s.Name.decode(errors="replace").rstrip('\x00'),
        s.VirtualAddress, s.Misc_VirtualSize, s.SizeOfRawData))

print("\n=== EXPORTS (%s) ===" % pe.OPTIONAL_HEADER.DATA_DIRECTORY[0].Size)
if hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
    for exp in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        n = exp.name.decode() if exp.name else f"ord_{exp.ordinal}"
        print("  %08x  %s" % (exp.address, n))
else:
    print("  (none)")

print("\n=== IMPORTS ===")
if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
    for dll in pe.DIRECTORY_ENTRY_IMPORT:
        names = []
        for imp in dll.imports:
            if imp.name:
                names.append(imp.name.decode())
        print("  %s (%d): %s" % (dll.dll.decode(), len(names), ", ".join(names)))
