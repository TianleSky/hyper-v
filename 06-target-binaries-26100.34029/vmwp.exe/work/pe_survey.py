import pefile, sys, json

pe = pefile.PE(sys.argv[1], fast_load=False)
out = {}
out["Machine"] = hex(pe.FILE_HEADER.Machine)
out["Characteristics"] = hex(pe.FILE_HEADER.Characteristics)
out["EntryPoint"] = hex(pe.OPTIONAL_HEADER.AddressOfEntryPoint + pe.OPTIONAL_HEADER.ImageBase)
out["ImageBase"] = hex(pe.OPTIONAL_HEADER.ImageBase)

# Exports
if hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
    exps = []
    for e in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        exps.append({"name": e.name.decode() if e.name else None,
                     "addr": hex(pe.OPTIONAL_HEADER.ImageBase + e.address),
                     "ordinal": e.ordinal})
    out["exports"] = exps
else:
    out["exports"] = []

# Imports
imps = {}
if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
    for d in pe.DIRECTORY_ENTRY_IMPORT:
        dll = d.dll.decode()
        names = []
        for i in d.imports:
            names.append(i.name.decode() if i.name else "#%d" % i.ordinal)
        imps[dll] = names
out["imports"] = imps

print(json.dumps(out, indent=1))
