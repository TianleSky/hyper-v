import re, sys, io
sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8', errors='replace')

DLL = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmsif.dll\vmsif.dll"
data = open(DLL, 'rb').read()

# ASCII strings
ascii_re = re.compile(rb'[\x20-\x7e]{5,200}')
seen = set()
for m in ascii_re.finditer(data):
    s = m.group().decode('ascii')
    low = s.lower()
    if any(k in low for k in ('\\\\', '\\device', 'vmsif', 'vmswitch', 'vmcompute', 'vmms', '{', 'guid', 'ioctl', '.sys', '.dll', '.exe', 'vmsmp', 'wan', 'vport', 'nic')):
        if s not in seen:
            seen.add(s)
            print(f"A @0x{m.start():X}: {s}")

print("===== UTF16 =====")
# UTF-16LE strings
u16_re = re.compile(rb'(?:[\x20-\x7e]\x00){5,200}')
for m in u16_re.finditer(data):
    s = m.group().decode('utf-16le')
    low = s.lower()
    if any(k in low for k in ('\\\\', '\\device', 'vmsif', 'vmswitch', 'vmcompute', 'vmms', '{', 'vmsmp', 'vport', 'nic', 'driver', 'ndis')):
        print(f"W @0x{m.start():X}: {s}")
