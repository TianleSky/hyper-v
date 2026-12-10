import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class VhdmpDump2 extends GhidraScript {
    DecompInterface di;

    String decomp(Function f) {
        DecompileResults r = di.decompileFunction(f, 120, monitor);
        return r != null && r.decompileCompleted() ? r.getDecompiledFunction().getC() : "!! decompile failed\n";
    }

    String resolvePtr(long v) {
        Address a = toAddr(v);
        Function f = currentProgram.getFunctionManager().getFunctionAt(a);
        if (f != null) return f.getName();
        Symbol s = currentProgram.getSymbolTable().getPrimarySymbol(a);
        if (s != null) return s.getName() + " (data)";
        return String.format("0x%016x", v);
    }

    void dumpStruct(String label, Address base, int len, PrintWriter pw) {
        pw.println("\n===== struct " + label + " @ " + base + " =====");
        Memory mem = currentProgram.getMemory();
        for (int off = 0; off < len; off += 8) {
            try {
                long v = mem.getLong(base.add(off));
                if (v != 0) {
                    pw.println(String.format("+0x%02x: 0x%016x  -> %s", off, v, resolvePtr(v)));
                } else {
                    pw.println(String.format("+0x%02x: 0", off));
                }
            } catch (Exception e) {
                pw.println(String.format("+0x%02x: <unreadable>", off));
            }
        }
    }

    public void run() throws Exception {
        String outDir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vhdmp.sys/work/";
        di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        di.openProgram(currentProgram);

        // ---- 1. decompile key dispatchers ----
        String[] targets = {
            "VhdmpStartIo", "VhdmpParserStartIo", "VhdmpFirstLevelIrpHandler",
            "VhdmpiControlObjectIrpHandler", "VhdmpiDiskDeviceControlHandler",
            "VhdmpiVhdControlObjectDeviceControlHandler", "VhdmpiNonPnpDeviceIrpHandler",
            "VhdmpiNonPnpDeviceControl", "VhdmpAdapterControl", "VhdmpResetBus",
            "VhdmpInitialize", "VhdmpFindAdapter", "VhdmpiInitializeVhdScsiParser",
            "VhdmpiInitializeIsoScsiParser", "VhdmpiPrepareIrp", "VhdmpiSrbExtensionSize"
        };
        FunctionManager fm = currentProgram.getFunctionManager();
        StringBuilder sb = new StringBuilder();
        for (String t : targets) {
            List<Symbol> syms = new ArrayList<>();
            currentProgram.getSymbolTable().getSymbols(t).forEachRemaining(syms::add);
            boolean found = false;
            for (Symbol s : syms) {
                Function f = fm.getFunctionAt(s.getAddress());
                if (f == null) continue;
                found = true;
                sb.append("\n////////// ").append(f.getName()).append(" @ ").append(f.getEntryPoint()).append(" //////////\n");
                sb.append(decomp(f));
            }
            if (!found) sb.append("\n!! NOT FOUND as function: ").append(t).append("\n");
        }
        try (PrintWriter pw = new PrintWriter(new FileWriter(outDir + "dispatchers.c"))) { pw.print(sb); }
        println("[wrote] dispatchers.c");

        // ---- 2. dump Parsers array and parser structs ----
        PrintWriter pw = new PrintWriter(new FileWriter(outDir + "parser_structs.txt"));
        for (String name : new String[]{"Parsers", "IsoParser"}) {
            List<Symbol> syms = new ArrayList<>();
            currentProgram.getSymbolTable().getSymbols(name).forEachRemaining(syms::add);
            for (Symbol s : syms) {
                Address base = s.getAddress();
                pw.println("\n##### symbol " + name + " @ " + base);
                dumpStruct(name, base, 0x30, pw);
                Memory mem = currentProgram.getMemory();
                // follow up to 3 pointers
                for (int i = 0; i < 3; i++) {
                    try {
                        long v = mem.getLong(base.add(i * 8));
                        if (v == 0) continue;
                        dumpStruct(name + "[" + i + "]", toAddr(v), 0x180, pw);
                    } catch (Exception e) { break; }
                }
            }
        }
        pw.close();
        println("[wrote] parser_structs.txt");
        di.dispose();
    }
}
