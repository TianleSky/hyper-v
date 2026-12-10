import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class VhdmpEntry extends GhidraScript {
    public void run() throws Exception {
        String outDir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vhdmp.sys/work/";
        println("=== program: " + currentProgram.getName() + "  base: " + currentProgram.getImageBase() + " ===");

        // 1. count functions, dump full name list
        FunctionIterator fi = currentProgram.getFunctionManager().getFunctions(true);
        int total = 0, named = 0, fun = 0;
        PrintWriter pw = new PrintWriter(new FileWriter(outDir + "functions.txt"));
        while (fi.hasNext()) {
            Function f = fi.next();
            total++;
            String n = f.getName();
            if (n.startsWith("FUN_")) fun++; else named++;
            pw.println(f.getEntryPoint() + "\t" + n);
        }
        pw.close();
        println("[stats] total=" + total + " pdbNamed=" + named + " funNNN=" + fun);

        // 2. external entry points (PE entry)
        SymbolTable st = currentProgram.getSymbolTable();
        for (Address a : st.getExternalEntryPointIterator()) {
            Function f = currentProgram.getFunctionManager().getFunctionAt(a);
            println("[PE-Entry] " + a + "  " + (f != null ? f.getName() : "?"));
        }

        // 3. xrefs to storport imports
        String[] targets = {"StorPortInitialize","StorPortExtendedFunction","StorPortNotification","StorPortGetLogicalUnit"};
        for (String t : targets) {
            List<Symbol> syms = new ArrayList<>();
            st.getSymbols(t).forEachRemaining(syms::add);
            if (syms.isEmpty()) { println("[missing-import] " + t); continue; }
            for (Symbol s : syms) {
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = currentProgram.getFunctionManager().getFunctionContaining(r.getFromAddress());
                    println("[XREF] " + t + " @ " + r.getFromAddress() + "  <- " +
                        (caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?"));
                }
            }
        }

        // 4. decompile DriverEntry (and its callers of StorPortInitialize)
        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        di.setOptions(opts);
        di.openProgram(currentProgram);
        LinkedHashSet<Function> toDecomp = new LinkedHashSet<>();
        for (Address a : st.getExternalEntryPointIterator()) {
            Function f = currentProgram.getFunctionManager().getFunctionAt(a);
            if (f != null) toDecomp.add(f);
        }
        // also decompile anything named *Entry/DriverEntry
        FunctionIterator fi2 = currentProgram.getFunctionManager().getFunctions(true);
        while (fi2.hasNext()) {
            Function f = fi2.next();
            String n = f.getName();
            if (n.contains("DriverEntry") || n.equals("entry")) toDecomp.add(f);
        }
        StringBuilder sb = new StringBuilder();
        for (Function f : toDecomp) {
            DecompileResults r = di.decompileFunction(f, 120, monitor);
            sb.append("\n////////// ").append(f.getName()).append(" @ ").append(f.getEntryPoint()).append(" //////////\n");
            sb.append(r != null && r.decompileCompleted() ? r.getDecompiledFunction().getC() : "!! decompile failed\n");
        }
        try (PrintWriter pw2 = new PrintWriter(new FileWriter(outDir + "driverentry.c"))) { pw2.print(sb); }
        println("[wrote] driverentry.c for " + toDecomp.size() + " function(s)");
        di.dispose();
    }
}
