import pefile, json, sys

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\Vid.sys\work\Vid_copy.sys"
pe = pefile.PE(path, fast_load=False)

out = []
out.append("=== BASIC ===")
out.append(f"Machine: {hex(pe.FILE_HEADER.Machine)}")
out.append(f"EntryPoint(RVA): {hex(pe.OPTIONAL_HEADER.AddressOfEntryPoint)}  VA: {hex(pe.OPTIONAL_HEADER.ImageBase + pe.OPTIONAL_HEADER.AddressOfEntryPoint)}")
out.append(f"ImageBase: {hex(pe.OPTIONAL_HEADER.ImageBase)}  SizeOfImage: {hex(pe.OPTIONAL_HEADER.SizeOfImage)}")
out.append(f"Subsystem: {pe.OPTIONAL_HEADER.Subsystem} (1=Native, 2=GUI, 3=Console)")
out.append(f"CheckSum: {hex(pe.OPTIONAL_HEADER.CheckSum)}")
try:
    out.append(f"Rich header / build: (skipped)")
except Exception:
    pass

out.append("\n=== SECTIONS ===")
for s in pe.sections:
    out.append(f"{s.Name.decode().rstrip(chr(0)):10s} VA={hex(s.VirtualAddress):>10s} VSize={hex(s.Misc_VirtualSize):>10s} RawSize={hex(s.SizeOfRawData):>10s} Char={hex(s.Characteristics)}")

out.append("\n=== EXPORTS ===")
exp = []
if hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
    for e in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        name = e.name.decode() if e.name else f"ord_{e.ordinal}"
        exp.append((e.ordinal, name, hex(pe.OPTIONAL_HEADER.ImageBase + e.address)))
    out.append(f"Count: {len(exp)}")
    for o, n, a in exp:
        out.append(f"  ord {o:>4}  {a}  {n}")
else:
    out.append("NO EXPORT DIRECTORY")

out.append("\n=== IMPORTS (by dll) ===")
if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
    for d in pe.DIRECTORY_ENTRY_IMPORT:
        names = []
        for i in d.imports:
            names.append(i.name.decode() if i.name else f"ord_{i.ordinal}")
        out.append(f"-- {d.dll.decode()} ({len(names)}) --")
        for n in names:
            out.append(f"    {n}")
else:
    out.append("NO IMPORTS")

txt = "\n".join(out)
with open(r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\Vid.sys\work\pe_recon.txt", "w", encoding="utf-8") as f:
    f.write(txt)
print(f"exports={len(exp) if hasattr(pe,'DIRECTORY_ENTRY_EXPORT') else 0}")
print("WROTE work\\pe_recon.txt")
