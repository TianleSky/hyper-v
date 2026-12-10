import struct, sys, os

def main(path, out_path):
    data = open(path, 'rb').read()
    e_lfanew = struct.unpack_from('<I', data, 0x3C)[0]
    assert data[e_lfanew:e_lfanew+4] == b'PE\0\0'
    machine, numsec, _, _, _, sizeopt, _ = struct.unpack_from('<HHIIIHH', data, e_lfanew+4)
    opt = e_lfanew + 24
    magic = struct.unpack_from('<H', data, opt)[0]
    if magic == 0x20b:
        imagebase = struct.unpack_from('<Q', data, opt+24)[0]
        secoff = opt + 112
    else:
        imagebase = struct.unpack_from('<I', data, opt+28)[0]
        secoff = opt + 96
    sections = []
    for i in range(numsec):
        o = secoff + i*40
        name = data[o:o+8].rstrip(b'\0').decode('ascii', 'replace')
        vsize, vaddr, rawsize, rawptr = struct.unpack_from('<IIII', data, o+8)
        chars = struct.unpack_from('<I', data, o+36)[0]
        sections.append((name, vaddr, vsize, rawptr, rawsize, chars))
    with open(out_path, 'w', encoding='utf-8', errors='replace') as f:
        f.write('IMAGEBASE 0x%x\n' % imagebase)
        for s in sections:
            f.write('SEC %-8s va=0x%x vs=0x%x raw=0x%x rs=0x%x chars=0x%x\n' % s)
        # ascii strings
        cur = bytearray(); start = 0
        def flush_ascii():
            nonlocal cur, start
            if len(cur) >= 5:
                f.write('A 0x%06x %s\n' % (start, cur.decode('ascii', 'replace')))
            cur = bytearray(); start = 0
        def flush_u():
            if len(cu) >= 5:
                f.write('U 0x%06x %s\n' % (startu, cu.decode('utf-16le', 'replace')))
        cu = bytearray(); startu = 0
        i = 0
        n = len(data)
        while i < n:
            b = data[i]
            if 0x20 <= b < 0x7f:
                if not cur: start = i
                cur.append(b)
            else:
                flush_ascii()
            # utf16
            if i+1 < n and b == 0:
                pass
            i += 1
        flush_ascii()
        # utf16le pass
        i = 0
        while i + 1 < n:
            ch = data[i]; nxt = data[i+1]
            if nxt == 0 and 0x20 <= ch < 0x7f:
                if not cu: startu = i
                cu.append(ch)
                i += 2
                continue
            flush_u()
            i += 1
        flush_u()

if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
