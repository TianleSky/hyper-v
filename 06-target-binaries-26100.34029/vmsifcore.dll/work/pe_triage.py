import pefile, sys, json

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsifcore.dll\vmsifcore.dll"
pe = pefile.PE(path)

print("=== HEADER ===")
print("Machine:", hex(pe.FILE_HEADER.Machine))
print("Subsystem:", pe.OPTIONAL_HEADER.Subsystem, "(2=GUI,3=Console,1=NATIVE)")
print("ImageBase:", hex(pe.OPTIONAL_HEADER.ImageBase))
print("AddressOfEntryPoint:", hex(pe.OPTIONAL_HEADER.AddressOfEntryPoint))
print("DLL Characteristics:", hex(pe.OPTIONAL_HEADER.DllCharacteristics))
print("Characteristics:", hex(pe.FILE_HEADER.Characteristics))

print("\n=== SECTIONS ===")
for s in pe.sections:
    print(f"  {s.Name.decode(errors='replace').strip(chr(0)):8s} VA={hex(s.VirtualAddress)} VSz={hex(s.Misc_VirtualSize if hasattr(s.Misc,'VirtualSize') else s.Misc)} RawSz={hex(s.SizeOfRawData)}")

print("\n=== EXPORTS ===")
if hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
    for exp in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        name = exp.name.decode() if exp.name else f"ord_{exp.ordinal}"
        print(f"  {hex(pe.OPTIONAL_HEADER.ImageBase + exp.address)}  {name}")
else:
    print("  (none)")

print("\n=== IMPORTS ===")
if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
    for entry in pe.DIRECTORY_ENTRY_IMPORT:
        print(f"  [{entry.dll.decode()}]")
        for imp in entry.imports:
            n = imp.name.decode() if imp.name else f"ord_{imp.ordinal}"
            print(f"    {n}")
else:
    print("  (none)")

print("\n=== DELAY IMPORTS ===")
if hasattr(pe, "DIRECTORY_ENTRY_DELAY_IMPORT"):
    for entry in pe.DIRECTORY_ENTRY_DELAY_IMPORT:
        print(f"  [{entry.dll.decode()}]")
        for imp in entry.imports:
            n = imp.name.decode() if imp.name else f"ord_{imp.ordinal}"
            print(f"    {n}")
else:
    print("  (none)")
