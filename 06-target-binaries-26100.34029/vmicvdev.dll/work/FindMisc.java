import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.util.*;

public class FindMisc extends GhidraScript {
    long rd(long v) { return v; }

    String guidAt(Memory mem, Address a) {
        try {
            byte[] b = new byte[16];
            mem.getBytes(a, b);
            int d1 = ((b[0]&0xff)) | ((b[1]&0xff)<<8) | ((b[2]&0xff)<<16) | ((b[3]&0xff)<<24);
            short d2 = (short)((b[4]&0xff) | (b[5]&0xff)<<8);
            short d3 = (short)((b[6]&0xff) | (b[7]&0xff)<<8);
            StringBuilder sb = new StringBuilder(String.format("{%08X-%04X-%04X-", d1, d2, d3));
            for (int i = 8; i < 10; i++) sb.append(String.format("%02X", b[i]));
            sb.append('-');
            for (int i = 10; i < 16; i++) sb.append(String.format("%02X", b[i]));
            sb.append('}');
            return sb.toString();
        } catch (Exception e) { return "<mem err>"; }
    }

    public void run() throws Exception {
        Program p = currentProgram;
        Memory mem = p.getMemory();
        FunctionManager fm = p.getFunctionManager();

        // 1. g_ObjectMap
        SymbolTable st = p.getSymbolTable();
        SymbolIterator it = st.getAllSymbols(true);
        while (it.hasNext()) {
            Symbol s = it.next();
            if (s.getName().contains("g_ObjectMap")) {
                println("[g_ObjectMap] " + s.getAddress());
                Address a = s.getAddress();
                for (int i = 0; i < 16; i++) {
                    Address ent = a.add(i * 0x30L);
                    if (!mem.contains(ent)) break;
                    try {
                        byte[] b = new byte[8];
                        mem.getBytes(ent, b);
                        long v = 0;
                        for (int k = 7; k >= 0; k--) v = (v << 8) | (b[k] & 0xffL);
                        if (v == 0) { println("  entry[" + i + "] NULL - end"); break; }
                        Address pa = toAddr(v);
                        Function f = fm.getFunctionAt(pa);
                        println("  entry[" + i + "] CLSID=" + guidAt(mem, pa) + "  factoryFn=" + (f != null ? f.getName() + " @ " + f.getEntryPoint() : Long.toHexString(v)));
                    } catch (Exception e) { println("  entry[" + i + "] err " + e.getMessage()); break; }
                }
            }
        }

        // 2. function containing string ref for ICVssParent::Initialize
        long[] strs = {0x180032a90L, 0x180032caeL}; // "[ICVssParent::Initialize] Enter", "request message type 2"
        for (long sa : strs) {
            Address sa2 = toAddr(sa);
            ReferenceIterator ri = p.getReferenceManager().getReferencesTo(sa2);
            boolean found = false;
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function f = fm.getFunctionContaining(r.getFromAddress());
                if (f != null) { println("[STRREF] " + Long.toHexString(sa) + " -> " + f.getName() + " @ " + f.getEntryPoint()); found = true; }
            }
            if (!found) println("[STRREF] " + Long.toHexString(sa) + " -> no direct ref found");
        }

        // 3. vtable scan in .rdata (0x18002d000..0x18003ee64): 3+ consecutive fn pointers
        println("[VFTSCAN] start");
        Address start = toAddr(0x18002d000L);
        Address end = toAddr(0x18003ee64L);
        Address a = start;
        while (a.compareTo(end) < 0) {
            int n = 0;
            Address run = a;
            while (run.compareTo(end) < 0 && n < 64) {
                long v;
                try {
                    byte[] b = new byte[8];
                    mem.getBytes(run, b);
                    v = 0;
                    for (int k = 7; k >= 0; k--) v = (v << 8) | (b[k] & 0xffL);
                } catch (Exception e) { break; }
                if (v < 0x180001000L || v > 0x18002c000L) break;
                if (fm.getFunctionAt(toAddr(v)) == null) break;
                n++;
                run = run.add(8);
            }
            if (n >= 4) {
                StringBuilder sb = new StringBuilder("[VFT] " + a + " (" + n + " slots):");
                for (int k = 0; k < Math.min(n, 14); k++) {
                    byte[] b = new byte[8];
                    mem.getBytes(a.add(k * 8L), b);
                    long v = 0;
                    for (int i = 7; i >= 0; i--) v = (v << 8) | (b[i] & 0xffL);
                    Function f = fm.getFunctionAt(toAddr(v));
                    sb.append(" [" + k + "]=" + (f != null ? f.getName() : Long.toHexString(v)));
                }
                println(sb.toString());
                a = run;
            } else {
                a = a.add(8);
            }
        }
        println("[VFTSCAN] done");
    }
}
