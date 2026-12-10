import struct, sys

def main(path):
    data = open(path, 'rb').read()
    # .rdata: va 0x1000 = raw 0x1000 (rawptr 0x1000), so file offset == rva
    base = 0x2000
    n = 0x132
    print('idx  code   statsid@+0x14  qword@+0    qword@+8    word@+0x10  word@+0x12')
    valid = []
    for i in range(n):
        off = base + i * 0x18
        q0 = struct.unpack_from('<Q', data, off)[0]
        q8 = struct.unpack_from('<Q', data, off + 8)[0]
        w10 = struct.unpack_from('<H', data, off + 0x10)[0]
        w12 = struct.unpack_from('<H', data, off + 0x12)[0]
        w14 = struct.unpack_from('<H', data, off + 0x14)[0]
        if w14 != 0 or w12 != 0 or w10 != 0 or q0 != 0 or q8 != 0:
            print('0x%03x 0x%03x  %5d  0x%016x 0x%016x 0x%04x 0x%04x' % (i, i, w14, q0, q8, w10, w12))
            valid.append(i)
    print('NONZERO entries: %d / %d' % (len(valid), n))
    print('valid codes:', ' '.join('0x%03x' % c for c in valid))

if __name__ == '__main__':
    main(sys.argv[1])
