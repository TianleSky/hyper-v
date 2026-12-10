import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.io.*;
import java.util.*;

public class DumpInventory extends GhidraScript {
    public void run() throws Exception {
        Program p = currentProgram;
        println("=== INVENTORY: " + p.getName() + " ===");
        Memory mem = p.getMemory();
        FunctionManager fm = p.getFunctionManager();
        SymbolTable st = p.getSymbolTable();

        // 1. Exports / entry points
        println("--- EXTERNAL ENTRY POINTS (exports + PE entry) ---");
        for (Address a : st.getExternalEntryPointIterator()) {
            Symbol s = st.getPrimarySymbol(a);
            println("[EP] " + a + "  " + (s != null ? s.getName() : "?"));
        }

        // 2. PDB loaded check
        int cppNames = 0, total = 0;
        FunctionIterator fi = fm.getFunctions(true);
        List<String> samples = new ArrayList<>();
        while (fi.hasNext()) {
            Function f = fi.next(); total++;
            if (f.getName().contains("::")) {
                cppNames++;
                if (samples.size() < 40) samples.add(f.getName() + " @ " + f.getEntryPoint());
            }
        }
        println("[PDB-CHECK] total functions=" + total + "  cpp-qualified names=" + cppNames);
        for (String s : samples) println("  " + s);

        // 3. All functions -> CSV
        PrintWriter csv = new PrintWriter(new FileWriter("D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmicvdev.dll/work/functions.csv"));
        csv.println("address,name,size");
        fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            long sz = f.getBody().getNumAddresses();
            csv.println(f.getEntryPoint() + ",\"" + f.getName().replace("\"", "'") + "\"," + sz);
        }
        csv.close();
        println("[CSV] work/functions.csv written");

        // 4. vftables: walk slots
        println("--- VFTABLES ---");
        List<Symbol> vfts = new ArrayList<>();
        SymbolIterator si = st.getAllSymbols(true);
        while (si.hasNext()) {
            Symbol s = si.next();
            if (s.getName().contains("`vftable'")) vfts.add(s);
        }
        vfts.sort(Comparator.comparing(Symbol::getAddress));
        for (Symbol s : vfts) {
            println("[VFT] " + s.getAddress() + "  " + s.getName());
            Address a = s.getAddress();
            for (int k = 0; k < 64; k++) {
                Address slot = a.add(k * 8L);
                if (!mem.contains(slot)) break;
                long v;
                try {
                    byte[] b = new byte[8];
                    mem.getBytes(slot, b);
                    v = 0;
                    for (int i = 7; i >= 0; i--) v = (v << 8) | (b[i] & 0xffL);
                } catch (Exception e) { break; }
                if (v == 0) break;
                // value is preferred VA; image base is 1 so VA==value
                Address fa = toAddr(v);
                Function f = fm.getFunctionAt(fa);
                if (f == null) f = fm.getFunctionContaining(fa);
                if (f == null) {
                    println("      slot[" + k + "] = 0x" + Long.toHexString(v) + " <no func>");
                    break;
                }
                println("      slot[" + k + "] = " + f.getName() + " @ " + f.getEntryPoint());
            }
        }

        // 5. xrefs to vmbuspiper imports
        println("--- XREFS TO vmbuspiper / key externals ---");
        String[] targets = {
            "VmbusPipeServerOfferChannel", "VmbusPipeServerConnectPipe",
            "SetVmErrInfo", "CreateXmlReader", "OpenSemaphoreW",
            "RegCreateKeyExW", "GetOverlappedResult", "CancelIo",
            "WaitForMultipleObjects", "CloseThreadpoolTimer", "StringFromCLSID"
        };
        for (String t : targets) {
            boolean found = false;
            SymbolIterator it = st.getAllSymbols(true);
            while (it.hasNext()) {
                Symbol s = it.next();
                if (!s.getName().equals(t)) continue;
                found = true;
                ReferenceIterator ri = p.getReferenceManager().getReferencesTo(s.getAddress());
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = fm.getFunctionContaining(r.getFromAddress());
                    println("[XREF] " + t + " <- " + (caller != null ? caller.getName() + " @ " + caller.getEntryPoint() : "?") + " (at " + r.getFromAddress() + ")");
                }
            }
            if (!found) println("[XREF] " + t + " : no local symbol (check import thunk)");
        }
        println("=== DONE ===");
    }
}
