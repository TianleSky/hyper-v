import pefile, struct, uuid, sys, os

GUID = uuid.UUID('{71710533-BEBA-4937-8319-B5DBEF9CCC36}')
needle = GUID.bytes_le

def verinfo(path):
    pe = pefile.PE(path, fast_load=True)
    pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_RESOURCE']])
    out = {}
    try:
        for fi in pe.FileInfo:
            for entry in fi:
                if hasattr(entry, 'Key') and entry.Key == b'StringFileInfo':
                    for st in entry.StringTable:
                        for k, v in st.entries.items():
                            out[k.decode()] = v.decode()
    except Exception:
        pass
    pe.close()
    return out

def find_guid_and_strings(path, targets=()):
    d = open(path, 'rb').read()
    idx = d.find(needle)
    res = []
    while idx != -1:
        res.append(hex(idx))
        idx = d.find(needle, idx + 1)
    hits = {}
    for t in targets:
        n = t.encode()
        hits[t] = d.count(n)
    return res, hits

files = [
    r"C:\Windows\System32\vmsif.dll",
    r"C:\Windows\System32\vmsifcore.dll",
    r"C:\Windows\System32\vmsifproxystub.dll",
    r"C:\Windows\System32\vmms.exe",
    r"C:\Windows\System32\vmcompute.exe",
    r"C:\Windows\System32\drivers\vmsif.sys",
]

for f in files:
    if not os.path.exists(f):
        print(f"--- {f}: MISSING locally")
        continue
    print(f"--- {f}")
    try:
        vi = verinfo(f)
        print(f"    FileDescription: {vi.get('FileDescription')}")
        print(f"    FileVersion: {vi.get('FileVersion')}")
        print(f"    ProductName: {vi.get('ProductName')}")
    except Exception as e:
        print(f"    verinfo fail: {e}")
    try:
        locs, hits = find_guid_and_strings(f)
        print(f"    GUID {GUID} occurrences: {locs}")
        interesting = ['vmsif', 'VmsIf', 'IVmsManagementEvents', 'vmms', 'vmcompute', 'HcsRpc', 'hvsocket', 'vmbus']
        for k in interesting:
            if hits.get(k):
                print(f"    string '{k}' count: {hits[k]}")
    except Exception as e:
        print(f"    scan fail: {e}")
