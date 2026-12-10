import sys, json
import pefile

path = sys.argv[1]
pe = pefile.PE(path)
ib = pe.OPTIONAL_HEADER.ImageBase
ep_rva = pe.OPTIONAL_HEADER.AddressOfEntryPoint
print("ImageBase=0x%x  EntryPointRVA=0x%x  EntryPointVA=0x%x" % (ib, ep_rva, ib + ep_rva))
print("Machine=0x%x  SizeOfImage=0x%x" % (pe.FILE_HEADER.Machine, pe.OPTIONAL_HEADER.SizeOfImage))
print("--- sections ---")
for s in pe.sections:
    name = s.Name.decode(errors="replace").rstrip("\x00")
    print("%-8s VA=0x%06x VSize=0x%06x RawSize=0x%06x chars=0x%08x" % (
        name, s.VirtualAddress, s.Misc_VirtualSize, s.SizeOfRawData, s.Characteristics))
print("--- exports (%d) ---" % len(pe.DIRECTORY_ENTRY_EXPORT.symbols) if hasattr(pe, "DIRECTORY_ENTRY_EXPORT") else "--- exports: NONE ---")
if hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
    for e in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        print("0x%x %s" % (e.address, e.name.decode(errors="replace") if e.name else "(noname)"))
print("--- imports ---")
if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
    for d in pe.DIRECTORY_ENTRY_IMPORT:
        dll = d.dll.decode(errors="replace")
        names = []
        for imp in d.imports:
            if imp.name:
                names.append(imp.name.decode(errors="replace"))
        print("[%s] %d : %s" % (dll, len(names), ", ".join(names)))
