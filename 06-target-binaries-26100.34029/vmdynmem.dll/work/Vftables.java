import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.io.*;
import java.util.*;

public class Vftables extends GhidraScript {
    public void run() throws Exception {
        String base = getScriptArgs().length > 0 ? getScriptArgs()[0]
            : "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmdynmem.dll/work";
        PrintWriter pw = new PrintWriter(new FileWriter(base + "/vftables.txt"));
        SymbolTable st = currentProgram.getSymbolTable();
        Memory mem = currentProgram.getMemory();
        FunctionManager fm = currentProgram.getFunctionManager();

        SymbolIterator it = st.getAllSymbols(true);
        int count = 0;
        while (it.hasNext()) {
            Symbol s = it.next();
            String n = s.getName();
            if (n.contains("vftable") || n.contains("vfptr") || n.contains("RTTI")) {
                pw.println("== " + s.getAddress() + "\t" + n);
                count++;
            }
        }
        pw.println("[count] " + count);

        // dump contents of vftables that contain our key functions
        String[] keys = {"OnReadCompletion", "OnMessageReceived", "OnMessageSent", "OnError",
                         "CreateInstance", "QueryInterface", "AddRef", "Release",
                         "EvtReceived", "TryProcessMessage", "Save", "Restore", "PowerOnRestore",
                         "CreateProtocolHandler", "DispatchTask", "SendProtocolMessage"};
        // find vftable data regions: scan .rdata for consecutive pointers into .text
        MemoryBlock rdata = null;
        for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
            if (b.getName().equals(".rdata")) rdata = b;
        }
        if (rdata != null) {
            Address a = rdata.getStart();
            Address end = rdata.getEnd();
            while (a.compareTo(end) <= 0) {
                try {
                    long v = mem.getLong(a);
                    if (v >= 0x180000000L && v < 0x180100000L) {
                        Function f = fm.getFunctionAt(toAddr(v));
                        if (f != null) {
                            String fn = f.getName();
                            boolean hit = false;
                            for (String k : keys) if (fn.contains(k)) { hit = true; break; }
                            if (hit) {
                                // print surrounding vtable context: this ptr and previous 2 / next 12 slots
                                StringBuilder sb = new StringBuilder();
                                Address start = a.subtract(0x18);
                                for (int j = 0; j < 16; j++) {
                                    Address slot = start.add(8L * j);
                                    long sv = mem.getLong(slot);
                                    Function sf = fm.getFunctionAt(toAddr(sv));
                                    if (sv >= 0x180000000L && sv < 0x180100000L && sf != null) {
                                        sb.append(slot + " -> " + sf.getName() + "\n");
                                    }
                                }
                                pw.println("-- vtable hit at " + a + " (" + fn + "):\n" + sb);
                            }
                        }
                    }
                } catch (Exception e) { }
                a = a.add(8);
            }
        }
        pw.close();
        println("[DONE] Vftables");
    }
}
