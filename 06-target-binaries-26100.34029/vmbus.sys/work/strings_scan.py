import re, sys

path = r"D:\Tools\AI\Msrc\hyper-v\06-target-binaries-26100.34029\vmbus.sys\vmbus.sys"
data = open(path, "rb").read()

# ascii strings >= 6
pat = re.compile(rb"[\x20-\x7e]{6,}")
hits = []
for m in pat.finditer(data):
    s = m.group().decode("ascii", "replace")
    hits.append((m.start(), s))

# wide strings
wpat = re.compile(rb"(?:[\x20-\x7e]\x00){5,}")
for m in wpat.finditer(data):
    s = m.group().decode("utf-16-le", "replace")
    hits.append((m.start(), s))

kw = ["VMBUS", "vmbus", "IOCTL", "Ioct", "\\Device", "\\??\\", "GUID", "{", "HvSocket",
      "hvsocket", "Message", "Channel", "GPADL", "Gpadl", "Save", "Restore", "Hibernate",
      "Callback", "VMBUS\\", "kmcl", "KMCL", "SINT", "Synic", "SynIc", "offer", "Offer",
      "rescind", "Rescind", "TL Connect", "TlConnect", "Hibernat", "evt", "Microsoft"]
sel = [(o, s) for (o, s) in hits if any(k in s for k in kw)]
sel.sort()
for o, s in sel:
    print("%08x  %s" % (o, s))
print("\nTOTAL strings scanned:", len(hits), "selected:", len(sel))
