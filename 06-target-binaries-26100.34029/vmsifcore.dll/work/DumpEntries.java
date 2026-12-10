import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.data.StringDataType;
import java.io.*;
import java.util.*;

public class DumpEntries extends GhidraScript {
    PrintWriter out;
    void p(String s) { out.println(s); }

    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmsifcore.dll/work/dump_entries.txt";
        out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        FunctionManager fm = currentProgram.getFunctionManager();
        ReferenceManager rm = currentProgram.getReferenceManager();

        p("=== PROGRAM: " + currentProgram.getName() + "  base=" + currentProgram.getImageBase() + " ===");
        p("ExecutableFormat: " + currentProgram.getExecutableFormat());

        // function stats: named (PDB/export) vs default FUN_
        int named = 0, deflt = 0, ext = 0, thunks = 0;
        List<Function> funcs = new ArrayList<>();
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next(); funcs.add(f);
            String n = f.getName();
            if (n.startsWith("FUN_") || n.startsWith(" thunk") || n.startsWith("unknown_")) deflt++;
            else named++;
            if (f.isExternal()) ext++;
            if (f.isThunk()) thunks++;
        }
        p("[STATS] totalFunctions=" + funcs.size() + " named=" + named + " defaultFUN=" + deflt
            + " external=" + ext + " thunks=" + thunks);

        // all functions
        p("\n=== ALL FUNCTIONS ===");
        for (Function f : funcs) {
            String t = "";
            if (f.isThunk() && f.getThunkedFunction(true) != null) t = "\tTHUNK->" + f.getThunkedFunction(true).getName();
            p(f.getEntryPoint() + "\t" + f.getName() + (f.isExternal() ? "\tEXTERNAL" : "") + t);
        }

        // external entry points (PE entry + exports)
        p("\n=== EXTERNAL ENTRY POINTS ===");
        for (Address a : currentProgram.getSymbolTable().getExternalEntryPointIterator()) {
            Function f = fm.getFunctionAt(a);
            Symbol s = currentProgram.getSymbolTable().getPrimarySymbol(a);
            p(a + "\t" + (f != null ? f.getName() : (s != null ? s.getName() : "?")));
        }

        // external (import) symbols and their callers
        p("\n=== IMPORTS AND CALLERS ===");
        SymbolIterator si = currentProgram.getSymbolTable().getAllSymbols(true);
        List<Symbol> exts = new ArrayList<>();
        while (si.hasNext()) {
            Symbol s = si.next();
            if (s.isExternal()) exts.add(s);
        }
        for (Symbol s : exts) {
            StringBuilder callers = new StringBuilder();
            ReferenceIterator ri = rm.getReferencesTo(s.getAddress());
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function c = fm.getFunctionContaining(r.getFromAddress());
                callers.append("  [" + r.getFromAddress() + " in " + (c != null ? c.getName() + "@" + c.getEntryPoint() : "?") + "]");
            }
            p(s.getName() + "  (" + s.getParentNamespace().getName() + ")" + callers);
        }

        // defined strings + referencing functions
        p("\n=== DEFINED STRINGS ===");
        DataIterator di = currentProgram.getListing().getDefinedData(true);
        while (di.hasNext()) {
            Data d = di.next();
            if (!(d.getDataType() instanceof StringDataType)) continue;
            Object v = d.getValue();
            String sv = v != null ? v.toString() : "";
            if (sv.length() == 0) continue;
            StringBuilder refs = new StringBuilder();
            ReferenceIterator ri = rm.getReferencesTo(d.getAddress());
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function c = fm.getFunctionContaining(r.getFromAddress());
                if (c != null) refs.append("  [" + c.getName() + "@" + c.getEntryPoint() + "]");
            }
            p(d.getAddress() + "\t" + sv.replace("\n", "\\n").replace("\r", "") + refs);
        }

        out.close();
        println("[DumpEntries] DONE -> " + outPath);
    }
}
