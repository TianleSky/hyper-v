import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class FindIoctlTable extends GhidraScript {
    PrintWriter out;
    void p(String s) { out.println(s); }

    static boolean startsWith(byte[] buf, int off, byte[] pat) {
        if (off + pat.length > buf.length) return false;
        for (int i = 0; i < pat.length; i++) if (buf[off + i] != pat[i]) return false;
        return true;
    }

    static byte[] wide(String s) {
        byte[] b = s.getBytes(java.nio.charset.StandardCharsets.US_ASCII);
        byte[] w = new byte[b.length * 2];
        for (int i = 0; i < b.length; i++) { w[i*2] = b[i]; w[i*2+1] = 0; }
        return w;
    }

    String readWideStr(Memory mem, Address a) {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < 192; i += 2) {
            try {
                byte lo = mem.getByte(a.add(i));
                byte hi = mem.getByte(a.add(i + 1));
                if ((lo == 0) && (hi == 0)) break;
                if (hi != 0 || lo < 0x20 || lo > 0x7e) { sb.append('?'); continue; }
                sb.append((char) (lo & 0xff));
            } catch (Exception e) { break; }
        }
        return sb.toString();
    }

    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmsifcore.dll/work/ioctl_table.txt";
        out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        Memory mem = currentProgram.getMemory();
        FunctionManager fm = currentProgram.getFunctionManager();
        ReferenceManager rm = currentProgram.getReferenceManager();

        byte[][] pats = {
            wide("IOCTL_"),
            wide("\\\\.\\VmSwitch"),
            wide("VmsCapabi")
        };
        String[] patNames = { "IOCTL_(wide)", "\\\\.\\VmSwitch(wide)", "VmsCapabi(wide)" };

        for (int pi = 0; pi < pats.length; pi++) {
            p("=== PATTERN " + patNames[pi] + " ===");
            // manual scan of initialized blocks
            List<Address> strings = new ArrayList<>();
            for (MemoryBlock b : mem.getBlocks()) {
                if (!b.isInitialized()) continue;
                Address bs = b.getStart();
                int size = (int) b.getSize();
                byte[] buf;
                try { buf = new byte[size]; int n = mem.getBytes(bs, buf); if (n != size) continue; }
                catch (Exception e) { continue; }
                for (int off = 0; off + pats[pi].length <= size; off++) {
                    if (startsWith(buf, off, pats[pi])) strings.add(bs.add(off));
                }
            }
            Set<Address> stringSet = new HashSet<>(strings);

            // scan for qword pointers to these strings
            Map<Address, List<Address>> ptrSites = new HashMap<>();
            for (MemoryBlock b : mem.getBlocks()) {
                if (!b.isInitialized()) continue;
                Address bs = b.getStart();
                int size = (int) b.getSize();
                byte[] buf;
                try { buf = new byte[size]; int n = mem.getBytes(bs, buf); if (n != size) continue; }
                catch (Exception e) { continue; }
                for (int off = 0; off + 8 <= size; off += 8) {
                    long v = 0;
                    for (int k = 7; k >= 0; k--) v = (v << 8) | (buf[off + k] & 0xffL);
                    if (v == 0) continue;
                    Address target = bs.getAddressSpace().getAddress(v);
                    if (stringSet.contains(target)) {
                        List<Address> l = ptrSites.get(target);
                        if (l == null) { l = new ArrayList<>(); ptrSites.put(target, l); }
                        l.add(bs.add(off));
                    }
                }
            }

            for (Address str : strings) {
                StringBuilder refs = new StringBuilder();
                for (Reference r : rm.getReferencesTo(str)) {
                    Function c = fm.getFunctionContaining(r.getFromAddress());
                    refs.append(" [ref " + r.getFromAddress() + (c != null ? " in " + c.getName() : "") + "]");
                }
                p(str + "  \"" + readWideStr(mem, str) + "\"" + refs);
                List<Address> sites = ptrSites.get(str);
                if (sites == null) { p("   (no qword pointer found)"); continue; }
                for (Address site : sites) {
                    p("   ptrslot@" + site);
                    Address lo = site.add(-0x40);
                    StringBuilder hex = new StringBuilder();
                    for (int i = 0; i < 0xa0; i += 8) {
                        long v = 0;
                        try {
                            byte[] bb = new byte[8];
                            int n = mem.getBytes(lo.add(i), bb);
                            if (n != 8) continue;
                            for (int k = 7; k >= 0; k--) v = (v << 8) | (bb[k] & 0xffL);
                        } catch (Exception e) { continue; }
                        hex.append(String.format(" +%02x:%016x", i, v));
                    }
                    p("   ctx" + hex);
                }
            }
        }
        out.close();
        println("[FindIoctlTable] DONE");
    }
}
