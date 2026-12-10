import struct, sys, re

def main(path):
    data = open(path, 'rb').read()
    e_lfanew = struct.unpack_from('<I', data, 0x3C)[0]
    numsec = struct.unpack_from('<H', data, e_lfanew+6)[0]
    sizeopt = struct.unpack_from('<H', data, e_lfanew+20)[0]
    opt = e_lfanew + 24
    imagebase = struct.unpack_from('<Q', data, opt+24)[0]
    secoff = opt + sizeopt
    sections = []
    for i in range(numsec):
        o = secoff + i*40
        name = data[o:o+8].rstrip(b'\0').decode('ascii', 'replace')
        vsize, vaddr, rawsize, rawptr = struct.unpack_from('<IIII', data, o+8)
        sections.append((name, vaddr, vsize, rawptr, rawsize))

    def off2rva(off):
        for name, va, vs, rp, rs in sections:
            if rp <= off < rp + rs:
                return va + (off - rp), name
        return None, None

    def scan_bytes(pattern, label, limit=200):
        print('=== %s ===' % label)
        cnt = 0
        for m in re.finditer(pattern, data, re.DOTALL):
            off = m.start()
            rva, sec = off2rva(off)
            ctx = data[max(0,off-4):off+12].hex()
            print('  off=0x%06x rva=0x%06x sec=%s ctx=%s' % (off, rva if rva else 0, sec, ctx))
            cnt += 1
            if cnt >= limit:
                print('  ... (limit)')
                break
        print('  total(shown)=%d' % cnt)

    # AMD SVM instructions
    scan_bytes(rb'\x0f\x01\xde', 'VMRUN')
    scan_bytes(rb'\x0f\x01\xda', 'VMLOAD')
    scan_bytes(rb'\x0f\x01\xdb', 'VMSAVE')
    scan_bytes(rb'\x0f\x01\xdc', 'STGI')
    scan_bytes(rb'\x0f\x01\xdd', 'CLGI')
    scan_bytes(rb'\x0f\x01\xdf', 'INVLPGA')
    scan_bytes(rb'\x0f\x01\xd9', 'VMMCALL')
    scan_bytes(rb'\x0f\x01\xc1', 'VMCALL')
    # RDMSR/WRMSR count only
    scan_bytes(rb'\x0f\x32', 'RDMSR', limit=5)
    scan_bytes(rb'\x0f\x30', 'WRMSR', limit=5)

    # scaled-index indirect CALL/JMP: FF /2 or FF /4 with SIB scale=8
    print('=== scaled CALL/JMP [idx*8...] ===')
    cnt = 0
    n = len(data)
    i = 0
    while i < n - 3:
        if data[i] == 0xFF:
            modrm = data[i+1]
            if modrm in (0x14, 0x15, 0x16, 0x17, 0x1c, 0x1d, 0x1e, 0x1f):
                sib = data[i+2]
                scale = sib >> 6
                if scale == 3:
                    rva, sec = off2rva(i)
                    print('  off=0x%06x rva=0x%06x sec=%s bytes=%s' % (i, rva if rva else 0, sec, data[i:i+8].hex()))
                    cnt += 1
                    if cnt > 100: break
        i += 1
    print('  total(shown)=%d' % cnt)

if __name__ == '__main__':
    main(sys.argv[1])
