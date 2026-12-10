import pefile, sys, json

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\VmsProxyHNic.sys\VmsProxyHNic.sys"
pe = pefile.PE(path, fast_load=True)
pe.parse_data_directories(directories=[
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_IMPORT'],
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_EXPORT'],
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_DEBUG'],
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_RESOURCE'],
])

print("=== BASIC ===")
print("Machine:", hex(pe.FILE_HEADER.Machine))
print("Subsystem:", pe.OPTIONAL_HEADER.Subsystem)
print("ImageBase:", hex(pe.OPTIONAL_HEADER.ImageBase))
print("AddressOfEntryPoint RVA:", hex(pe.OPTIONAL_HEADER.AddressOfEntryPoint),
      " VA:", hex(pe.OPTIONAL_HEADER.ImageBase + pe.OPTIONAL_HEADER.AddressOfEntryPoint))
print("Sections:")
for s in pe.sections:
    print("  %-8s VA=%08x VSize=%x Raw=%x" % (s.Name.decode(errors='replace').rstrip('\x00'),
          s.VirtualAddress, s.Misc_VirtualSize, s.SizeOfRawData))

print("\n=== EXPORTS ===")
if hasattr(pe, 'DIRECTORY_ENTRY_EXPORT'):
    for exp in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        print("  %s ordinal=%d RVA=%s" % (exp.name, exp.ordinal, hex(exp.address) if exp.address is not None else '?'))
else:
    print("  (none)")

print("\n=== IMPORTS ===")
if hasattr(pe, 'DIRECTORY_ENTRY_IMPORT'):
    for entry in pe.DIRECTORY_ENTRY_IMPORT:
        print("  -- %s (%d funcs)" % (entry.dll.decode(), len(entry.imports)))
        for imp in entry.imports:
            nm = imp.name.decode() if imp.name else "ord#%d" % imp.ordinal
            print("      %s" % nm)
else:
    print("  (none)")

print("\n=== DEBUG (PDB path) ===")
if hasattr(pe, 'DIRECTORY_ENTRY_DEBUG'):
    for d in pe.DIRECTORY_ENTRY_DEBUG:
        if d.struct.Type == 2:  # CODEVIEW
            data = d.entry
            try:
                print("  PDB:", data.PdbFileName.decode(errors='replace'))
                print("  GUID:", str(data.Signature_Guid), "Age:", data.Age)
            except Exception as e:
                print("  parse err", e)

print("\n=== STRINGS (Unicode+ASCII, >=6 chars, sample) ===")
data = open(path,'rb').read()
import re
asc = set(re.findall(rb'[\x20-\x7e]{6,}', data))
uni_raw = re.findall(rb'(?:[\x20-\x7e]\x00){6,}', data)
uni = set(u.decode('utf-16le') for u in uni_raw)
print("-- ASCII (%d):" % len(asc))
for s in sorted(asc)[:120]:
    print("   ", s.decode())
print("-- UNICODE (%d):" % len(uni))
for s in sorted(uni)[:120]:
    print("   ", s)
