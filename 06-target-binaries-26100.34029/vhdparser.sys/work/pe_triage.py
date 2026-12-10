import pefile, sys, hashlib

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vhdparser.sys\vhdparser.sys"
pe = pefile.PE(path, fast_load=False)
pe.parse_data_directories()

print("=== BASIC ===")
print("Machine:", hex(pe.FILE_HEADER.Machine))
print("TimeDateStamp:", hex(pe.FILE_HEADER.TimeDateStamp), "(epoch)", pe.FILE_HEADER.TimeDateStamp)
print("AddressOfEntryPoint: RVA", hex(pe.OPTIONAL_HEADER.AddressOfEntryPoint))
print("ImageBase:", hex(pe.OPTIONAL_HEADER.ImageBase))
print("SizeOfImage:", hex(pe.OPTIONAL_HEADER.SizeOfImage))
print("Subsystem:", pe.OPTIONAL_HEADER.Subsystem, "(1=Native, 2=GUI, 3=CUI)")
print("Characteristics:", hex(pe.FILE_HEADER.Characteristics))
md5 = hashlib.md5(open(path,'rb').read()).hexdigest()
sha = hashlib.sha256(open(path,'rb').read()).hexdigest()
print("MD5:", md5)
print("SHA256:", sha)

print("\n=== SECTIONS ===")
for s in pe.sections:
    name = s.Name.rstrip(b"\x00").decode(errors="replace")
    print(f"{name:10s} VA=0x{s.VirtualAddress:06x} VSize=0x{s.Misc_VirtualSize:06x} RawPtr=0x{s.PointerToRawData:06x} RawSize=0x{s.SizeOfRawData:06x} Char=0x{s.Characteristics:08x}")

print("\n=== EXPORTS ===")
if hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
    for exp in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        print(f"  ord={exp.ordinal} rva=0x{exp.address:x} name={exp.name}")
else:
    print("  (no export directory)")

print("\n=== IMPORTS ===")
if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
    for entry in pe.DIRECTORY_ENTRY_IMPORT:
        print(f"  [{entry.dll.decode()}]")
        for imp in entry.imports:
            nm = imp.name.decode() if imp.name else f"ord{imp.ordinal}"
            print(f"    0x{imp.address:x} {nm}")
else:
    print("  (no imports)")

print("\n=== DEBUG (PDB path) ===")
if hasattr(pe, "DIRECTORY_ENTRY_DEBUG"):
    for d in pe.DIRECTORY_ENTRY_DEBUG:
        if d.entry and hasattr(d.entry, "PdbFileName"):
            print("  PDB:", d.entry.PdbFileName)
            print("  Guid:", d.entry.Signature_String if hasattr(d.entry,'Signature_String') else "")
        else:
            print("  type:", d.struct.Type, "len:", d.struct.SizeOfData)
else:
    print("  (no debug directory)")

print("\n=== RESOURCES ===")
if hasattr(pe, "DIRECTORY_ENTRY_RESOURCE"):
    for rt in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        tname = rt.name if rt.name else pefile.RESOURCE_TYPE.get(rt.struct.Id, rt.struct.Id)
        print("  type:", tname, "entries:", len(rt.directory.entries))
else:
    print("  (no resources)")
