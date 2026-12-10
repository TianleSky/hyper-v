import sys, re

data = open(sys.argv[1], "rb").read()
out = open(sys.argv[2], "w", encoding="utf-8", errors="replace")

def printable(b):
    return all(32 <= c < 127 or c in (9, 10, 13) for c in b)

# ASCII strings >= 6
i = 0
n = len(data)
cur = []
while i < n:
    c = data[i]
    if printable([c]):
        cur.append(chr(c))
    else:
        if len(cur) >= 6:
            out.write("A %08x %s\n" % (i - len(cur), "".join(cur)))
        cur = []
    i += 1

# UTF-16LE strings >= 6 chars
cur = []
i = 0
start = 0
while i + 1 < n:
    c = data[i] | (data[i+1] << 8)
    if 32 <= c < 127:
        if not cur:
            start = i
        cur.append(chr(c))
    else:
        if c == 0 and len(cur) >= 6:
            out.write("W %08x %s\n" % (start, "".join(cur)))
        cur = []
    i += 2
out.close()
print("done")
