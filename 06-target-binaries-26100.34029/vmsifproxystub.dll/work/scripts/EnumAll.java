import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.io.*;
import java.util.*;

public class EnumAll extends GhidraScript {
    PrintWriter out;

    void w(String s) { out.println(s); }

    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmsifproxystub.dll/work/inventory.txt";
        out = new PrintWriter(new FileWriter(outPath));

        Program p = currentProgram;
        w("=== PROGRAM: " + p.getName() + "  ImageBase: " + p.getImageBase() + " ===");

        // memory blocks
        w("\n=== MEMORY BLOCKS ===");
        for (MemoryBlock mb : p.getMemory().getBlocks()) {
            w("  " + mb.getName() + "  " + mb.getStart() + "-" + mb.getEnd() +
              "  size=0x" + Long.toHexString(mb.getSize()) + (mb.isExecute() ? " X" : ""));
        }

        // external entry points (exports)
        w("\n=== EXTERNAL ENTRY POINTS (exports) ===");
        SymbolTable st = p.getSymbolTable();
        FunctionManager fm = p.getFunctionManager();
        for (Address a : st.getExternalEntryPointIterator()) {
            Function f = fm.getFunctionAt(a);
            w("  " + a + "  " + (f != null ? f.getName() : "?"));
        }

        // all functions
        w("\n=== ALL FUNCTIONS (address, name, size, source) ===");
        List<String> lines = new ArrayList<>();
        FunctionIterator fi = fm.getFunctions(true);
        int n = 0;
        while (fi.hasNext()) {
            Function f = fi.next();
            n++;
            long sz = f.getBody().getNumAddresses();
            lines.add("  " + f.getEntryPoint() + "  " + String.format("%-55s", f.getName()) +
                      "  size=0x" + Long.toHexString(sz) + "  src=" + f.getSymbol().getSource());
        }
        for (String l : lines) w(l);
        w("  TOTAL FUNCTIONS: " + n);

        // all non-default symbols (data labels from PDB, etc.)
        w("\n=== SYMBOLS (non-default source) in .rdata/.data/fothk ===");
        SymbolIterator si = st.getAllSymbols(true);
        Map<Address, List<Symbol>> byAddr = new TreeMap<>();
        while (si.hasNext()) {
            Symbol s = si.next();
            if (s.getSource() == SourceType.DEFAULT) continue;
            Address a = s.getAddress();
            if (a == null || a.isExternalAddress() || a.isMemoryAddress() == false) continue;
            byAddr.computeIfAbsent(a, k -> new ArrayList<>()).add(s);
        }
        for (Map.Entry<Address, List<Symbol>> e : byAddr.entrySet()) {
            for (Symbol s : e.getValue()) {
                String symType = s.getSymbolType().toString();
                if (symType.equals("Function")) continue;
                w("  " + e.getKey() + "  [" + symType + "] " + s.getName() + " (src=" + s.getSource() + ")");
            }
        }

        // thunks to imports and their callers
        w("\n=== IMPORT THUNKS and CALLERS ===");
        for (MemoryBlock mb : p.getMemory().getBlocks()) {
            if (!mb.getName().equals("fothk")) continue;
            Address a = mb.getStart();
            while (a.compareTo(mb.getEnd()) <= 0) {
                Function f = fm.getFunctionAt(a);
                if (f != null) {
                    w("  thunk " + a + "  " + f.getName());
                    ReferenceIterator ri = p.getReferenceManager().getReferencesTo(a);
                    while (ri.hasNext()) {
                        Reference r = ri.next();
                        Function caller = fm.getFunctionContaining(r.getFromAddress());
                        w("      <- " + r.getFromAddress() + " in " +
                          (caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?"));
                    }
                }
                a = a.add(8);
            }
        }

        out.close();
        println("WROTE: " + outPath);
    }
}
