import struct, sys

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
        chars = struct.unpack_from('<I', data, o+36)[0]
        sections.append((name, vaddr, vsize, rawptr, rawsize, chars))
    print('IMAGEBASE 0x%x' % imagebase)
    for s in sections:
        print('SEC %-8s va=0x%x vs=0x%x raw=0x%x rs=0x%x chars=0x%x' % s)

    def rva2off(rva):
        for name, va, vs, rp, rs, ch in sections:
            if va <= rva < va + max(vs, rs):
                return rp + (rva - va)
        return None

    def secname(rva):
        for name, va, vs, rp, rs, ch in sections:
            if va <= rva < va + max(vs, rs):
                return name
        return '?'

    # find reloc dir
    ddoff = opt + 112
    reloc_rva, reloc_size = struct.unpack_from('<II', data, ddoff + 5*8)
    print('RELOC dir rva=0x%x size=0x%x' % (reloc_rva, reloc_size))
    off = rva2off(reloc_rva)
    end = off + reloc_size
    counts = {}
    dir64 = []
    while off < end:
        page_rva, blocksize = struct.unpack_from('<II', data, off)
        if blocksize == 0:
            break
        n = (blocksize - 8) // 2
        for i in range(n):
            ent = struct.unpack_from('<H', data, off + 8 + i*2)[0]
            typ = ent >> 12
            rva = page_rva + (ent & 0xFFF)
            counts[typ] = counts.get(typ, 0) + 1
            if typ == 10:  # DIR64
                dir64.append(rva)
        off += blocksize
    print('RELOC types:', counts)
    print('DIR64 count:', len(dir64))

    # read stored values of DIR64 entries; cluster consecutive rvas
    pts = []
    for rva in dir64:
        o = rva2off(rva)
        v = struct.unpack_from('<Q', data, o)[0]
        pts.append((rva, v))
    # cluster: rva consecutive (step 8) and values in image
    clusters = []
    cur = []
    for rva, v in pts:
        intext = secname(v - imagebase) if imagebase <= v < imagebase + 0x10000000 else None
        inimg = imagebase <= v < imagebase + 0x10000000
        if cur and (rva - cur[-1][0] == 8):
            cur.append((rva, v))
        else:
            if len(cur) >= 4:
                clusters.append(cur)
            cur = [(rva, v)]
    if len(cur) >= 4:
        clusters.append(cur)
    print('CLUSTERS (>=4 consecutive DIR64 slots):')
    for c in clusters:
        rvas = [x[0] for x in c]
        intext = sum(1 for _, v in c if secname(v - imagebase) in ('.text', 'Pad2'))
        print('RVA 0x%x - 0x%x  count=%d  into_text=%d  sec=%s' %
              (rvas[0], rvas[-1], len(c), intext, secname(rvas[0])))
        for rva, v in c[:400]:
            tv = v - imagebase
            sn = secname(tv) if tv >= 0 else '?'
            print('    rva=0x%06x -> 0x%x (rva 0x%06x, sec %s)' % (rva, v, tv, sn))

if __name__ == '__main__':
    main(sys.argv[1])
