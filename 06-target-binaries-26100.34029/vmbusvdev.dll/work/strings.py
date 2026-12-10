import re, sys

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmbusvdev.dll\work\vmbusvdev_copy.dll"
data = open(path, "rb").read()

pat_ascii = re.compile(rb"[\x20-\x7e]{5,}")
pat_utf16 = re.compile(rb"(?:[\x20-\x7e]\x00){5,}")

out = open(r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmbusvdev.dll\work\strings_all.txt", "w", encoding="utf-8", errors="replace")
for m in pat_ascii.finditer(data):
    s = m.group().decode("ascii", "replace")
    out.write(f"A@{m.start():08x}  {s}\n")
for m in pat_utf16.finditer(data):
    s = m.group().decode("utf-16-le", "replace")
    out.write(f"W@{m.start():08x}  {s}\n")
out.close()
print("done")
