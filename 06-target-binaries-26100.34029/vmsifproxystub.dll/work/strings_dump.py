import sys, re

path = sys.argv[1]
data = open(path, 'rb').read()

def ascii_strings(d, minlen=4):
    cur = bytearray(); start = 0
    for i, b in enumerate(d):
        if 32 <= b < 127:
            if not cur: start = i
            cur.append(b)
        else:
            if len(cur) >= minlen:
                yield start, cur.decode('ascii')
            cur = bytearray()
    if len(cur) >= minlen:
        yield start, cur.decode('ascii')

def utf16_strings(d, minlen=4):
    # crude: look for runs of ascii chars followed by 0x00
    i = 0
    while i < len(d) - 1:
        start = i; out = []
        while i < len(d) - 1 and 32 <= d[i] < 127 and d[i+1] == 0:
            out.append(chr(d[i])); i += 2
        if len(out) >= minlen:
            yield start, ''.join(out)
            i = start + 1 + 2*len(out)  # allow overlap -1
        else:
            i = start + 1

print("===== ASCII strings (offset, text) =====")
for off, s in ascii_strings(data):
    print(f"0x{off:06X}  {s}")
print("\n===== UTF16LE strings =====")
for off, s in utf16_strings(data):
    print(f"0x{off:06X}  {s}")
