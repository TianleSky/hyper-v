import re, sys
data = open(r'D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\hvix64.exe','rb').read()

def rva_to_off(pe, rva):
    for s in pe.sections:
        if s.VirtualAddress <= rva < s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData):
            return s.PointerToRawData + (rva - s.VirtualAddress)
    return None

import pefile
pe = pefile.PE(r'D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\hvix64.exe')
ib = pe.OPTIONAL_HEADER.ImageBase

out = open(r'D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\hvix64.exe\work\strings.txt','w',encoding='utf-8',errors='replace')
# ASCII strings >=4
for m in re.finditer(rb'[\x20-\x7e]{4,}', data):
    s = m.group().decode()
    # find section to compute RVA
    rva = None
    for sec in pe.sections:
        if sec.PointerToRawData <= m.start() < sec.PointerToRawData + sec.SizeOfRawData:
            rva = sec.VirtualAddress + (m.start() - sec.PointerToRawData)
            break
    out.write('%08x\t%s\n' % (rva if rva is not None else 0xFFFFFFFF, s))
# UTF-16LE strings >=4 chars
for m in re.finditer(rb'(?:[\x20-\x7e]\x00){4,}', data):
    s = m.group().decode('utf-16le')
    rva = None
    for sec in pe.sections:
        if sec.PointerToRawData <= m.start() < sec.PointerToRawData + sec.SizeOfRawData:
            rva = sec.VirtualAddress + (m.start() - sec.PointerToRawData)
            break
    out.write('%08x\tW:%s\n' % (rva if rva is not None else 0xFFFFFFFF, s))
out.close()
print('done')
