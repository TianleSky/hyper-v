import struct, sys

BASE = 0xfffff80000000000
DEFAULT = 0x245480  # rva of the shared "invalid hypercall" handler

# documented / corroborated name map (TLFS / hvhdk_mini, size-corroborated)
# value: (name, confidence)  conf: 1=strong(TLFS+size match), 2=medium(hvhdk+size), 0=unknown
NAMES = {
 0x001: ('HvCallSendSyntheticClusterIpi', 1),
 0x002: ('HvCallFlushVirtualAddressSpace', 1),
 0x003: ('HvCallFlushVirtualAddressList', 1),
 0x004: ('疑似 HvCallSwitchVirtualAddressSpace', 2),
 0x005: ('疑似 HvCallFlushLogicalAddressSpace', 2),
 0x006: ('疑似 HvCallFlushLogicalAddressList', 2),
 0x008: ('HvCallNotifyLongSpinWait', 1),
 0x00D: ('疑似 VTL/VSM 管理（EnablePartitionVtl 族）', 2),
 0x00E: ('疑似 VTL/VSM 管理', 2),
 0x00F: ('疑似 VTL/VSM 管理（输入0xF0，似 EnableVpVtl）', 2),
 0x010: ('疑似 VTL/VSM 管理', 2),
 0x011: ('疑似 HvCallVtlCall', 2),
 0x012: ('疑似 HvCallVtlReturn', 2),
 0x013: ('HvCallFlushVirtualAddressSpaceEx', 1),
 0x014: ('HvCallFlushVirtualAddressListEx', 1),
 0x015: ('HvCallSendSyntheticClusterIpiEx', 1),
 0x01D: ('疑似 HvCallGpaPageSetVisibility', 2),
 0x041: ('HvCallCreatePartition', 1),
 0x042: ('HvCallDeletePartition', 1),
 0x043: ('HvCallGetPartitionProperty', 1),
 0x044: ('HvCallSetPartitionProperty', 1),
 0x046: ('疑似 HvCallGetPartitionId', 2),
 0x047: ('疑似 HvCallGetVpIndexFromApicId', 2),
 0x04B: ('HvCallMapGpaPages', 1),
 0x04C: ('HvCallUnmapGpaPages', 1),
 0x04D: ('HvCallCreatePort', 1),
 0x04E: ('HvCallCreateVp', 1),
 0x04F: ('HvCallDeleteVp', 1),
 0x050: ('HvCallGetVpRegisters', 1),
 0x051: ('HvCallSetVpRegisters', 1),
 0x055: ('疑似 HvCallConnectPort', 2),
 0x056: ('疑似 HvCallDeletePort', 2),
 0x05C: ('HvCallPostMessage', 1),
 0x05D: ('HvCallSignalEvent', 1),
 0x05E: ('HvCallPostMessageDirect', 1),
 0x05F: ('HvCallSignalEventDirect', 1),
 0x06C: ('疑似 HvCallMapVpStateBuffer', 2),
 0x06D: ('疑似 HvCallMapVpStateBufferLarge', 2),
 0x06E: ('疑似 HvCallUnmapVpStateBuffer', 2),
 0x07E: ('HvCallRetargetDeviceInterrupt', 1),
 0x082: ('疑似 HvCallMapDeviceInterrupt', 2),
 0x083: ('疑似 HvCallUnmapDeviceInterrupt', 2),
 0x099: ('疑似 HvCallTranslateVirtualAddressEx', 2),
 0x114: ('疑似（快速调用白名单成员，能力位0x2000000000）', 0),
}

def main(path_bin, out):
    data = open(path_bin, 'rb').read()
    base = 0x2000
    n = 0x132
    rows = []
    total_impl = 0
    for i in range(n):
        off = base + i * 0x18
        h = struct.unpack_from('<Q', data, off)[0]
        q8 = struct.unpack_from('<Q', data, off + 8)[0]
        w14 = struct.unpack_from('<H', data, off + 0x14)[0]
        hrva = h - BASE
        code = struct.unpack_from('<H', data, off + 8)[0]
        flags = struct.unpack_from('<H', data, off + 0xA)[0]
        insz = struct.unpack_from('<H', data, off + 0xC)[0]
        rep = struct.unpack_from('<H', data, off + 0xE)[0]
        fast = struct.unpack_from('<H', data, off + 0x12)[0]
        if hrva == DEFAULT:
            continue
        total_impl += 1
        name, conf = NAMES.get(i, ('未确认', 0))
        rows.append('| 0x%03X | FUN_%08x%08x | %s | %d | %d | 0x%04X | %d | %d |' % (
            i, hrva >> 32, hrva & 0xFFFFFFFF if False else 0, name, insz, rep, flags, fast, w14)
            if False else '| 0x%03X | FUN_%016x | %s | %d | %d | 0x%04X | %d | %d |' % (
            i, BASE + hrva, name, insz, rep, flags, fast, w14))
    with open(out, 'w', encoding='utf-8') as f:
        f.write('| 调用码 | 处理函数 | 名称/角色（推断） | 输入尺寸 | rep元素 | flags | fast尺寸 | statsID |\n')
        f.write('|---|---|---|---|---|---|---|---|\n')
        for r in rows:
            f.write(r + '\n')
    print('implemented=%d total=%d' % (total_impl, n))

if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
