import pefile, re, sys

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\VmsProxy.sys\VmsProxy.sys"
data = open(path, 'rb').read()
pe = pefile.PE(path, fast_load=True)
ib = pe.OPTIONAL_HEADER.ImageBase

print("--- ASCII strings (>=4) with RVA ---")
for s in pe.sections:
    name = s.Name.decode(errors='replace').rstrip('\x00')
    raw = s.get_data()
    for m in re.finditer(rb'[\x20-\x7e]{4,}', raw):
        rva = s.VirtualAddress + m.start()
        txt = m.group().decode('ascii')
        print(f"  {name} RVA 0x{rva:X} VA 0x{ib+rva:X}: {txt}")

print("\n--- UTF-16LE strings (>=4 chars) with RVA ---")
for s in pe.sections:
    name = s.Name.decode(errors='replace').rstrip('\x00')
    raw = s.get_data()
    for m in re.finditer(rb'(?:[\x20-\x7e]\x00){4,}', raw):
        rva = s.VirtualAddress + m.start()
        txt = m.group().decode('utf-16le')
        print(f"  {name} RVA 0x{rva:X} VA 0x{ib+rva:X}: {txt}")
