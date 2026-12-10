import struct, sys, re

path = sys.argv[1]
out = open(sys.argv[2], 'w', encoding='utf-8', errors='replace')
data = open(path, 'rb').read()

pat = re.compile(rb'[\x20-\x7e]{5,}')
rows = []
for m in pat.finditer(data):
    s = m.group().decode('ascii', 'replace')
    rows.append((m.start(), s, 'A'))
pat16 = re.compile(rb'(?:[\x20-\x7e]\x00){5,}')
for m in pat16.finditer(data):
    s = m.group().decode('utf-16le', 'replace')
    rows.append((m.start(), s, 'W'))
rows.sort()
for off, s, t in rows:
    out.write(f"0x{off:07x} [{t}] {s}\n")
print(f"{len(rows)} strings -> {sys.argv[2]}")
