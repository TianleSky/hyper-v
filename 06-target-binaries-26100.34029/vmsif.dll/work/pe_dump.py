import pefile, os, sys, io
sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8', errors='replace')

DLL = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsif.dll\vmsif.dll"
OUT = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsif.dll\work\exports_full.txt"

pe = pefile.PE(DLL, fast_load=True)
pe.parse_data_directories(directories=[
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_EXPORT'],
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_RESOURCE'],
    pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_DEBUG'],
])

lines = []
lines.append(f"EntryPoint RVA 0x{pe.OPTIONAL_HEADER.AddressOfEntryPoint:X} -> VA 0x{pe.OPTIONAL_HEADER.ImageBase + pe.OPTIONAL_HEADER.AddressOfEntryPoint:X}")

# Version info
try:
    vi = pe.FileInfo[0]
    for entry in vi:
        if hasattr(entry, 'StringTable'):
            for st in entry.StringTable:
                for k, v in st.entries.items():
                    lines.append(f"VERSION {k.decode(errors='replace')}: {v.decode(errors='replace')}")
except Exception as e:
    lines.append(f"version info err: {e}")

# Debug directory (PDB path)
for d in pe.DIRECTORY_ENTRY_DEBUG:
    try:
        lines.append(f"DEBUG {d.struct.Type} {d.entry.PdbFileName if hasattr(d.entry,'PdbFileName') else ''}")
    except Exception:
        pass

exps = pe.DIRECTORY_ENTRY_EXPORT.symbols
lines.append(f"TOTAL EXPORTS: {len(exps)}")
lines.append("RVA\tORD\tNAME")
for e in sorted(exps, key=lambda x: x.address):
    nm = e.name.decode(errors='replace') if e.name else f"ord_{e.ordinal}"
    lines.append(f"0x{e.address:X}\t{e.ordinal}\t{nm}")

with open(OUT, 'w', encoding='utf-8') as f:
    f.write("\n".join(lines))
print(f"WROTE {OUT}  ({len(exps)} exports)")
