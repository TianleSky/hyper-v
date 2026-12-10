import re, sys

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsifcore.dll\vmsifcore.dll"
data = open(path, "rb").read()

# section map: VA->file offset rough via sections (pefile optional); just report raw offsets
print("=== ASCII strings (>=4) ===")
for m in re.finditer(rb"[\x20-\x7e]{4,}", data):
    s = m.group().decode("ascii")
    off = m.start()
    print(f"{off:#08x}  {s}")

print("\n=== UTF-16LE strings (>=4) ===")
for m in re.finditer(rb"(?:[\x20-\x7e]\x00){4,}", data):
    s = m.group().decode("utf-16le")
    off = m.start()
    print(f"{off:#08x}  {s}")
