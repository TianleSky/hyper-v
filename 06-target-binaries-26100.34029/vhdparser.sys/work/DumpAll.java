import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.data.*;
import ghidra.program.model.mem.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class DumpAll extends GhidraScript {

    static String OUT = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vhdparser.sys/work/";

    public void run() throws Exception {
        Program prog = currentProgram;
        println("[DumpAll] program = " + prog.getName() + " imageBase = " + prog.getImageBase());

        PrintWriter pwLog = open(OUT + "run_log.txt");
        PrintWriter pwFuncs = open(OUT + "functions.txt");
        PrintWriter pwXref = open(OUT + "xrefs_imports.txt");
        PrintWriter pwPtr = open(OUT + "funcptr_data.txt");
        PrintWriter pwDecomp = open(OUT + "decomp_all.txt");

        FunctionManager fm = prog.getFunctionManager();

        // ---- 1. all functions ----
        int total = 0, named = 0;
        List<Function> funcs = new ArrayList<>();
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) { Function f = fi.next(); funcs.add(f); total++; }
        for (Function f : funcs) {
            String n = f.getName();
            if (!n.startsWith("FUN_") && !n.startsWith("thunk_FUN_")) named++;
            pwFuncs.println(f.getEntryPoint() + "  " + n + "  size=" + f.getBody().getNumAddresses());
        }
        pwLog.println("total functions: " + total + ", with real names: " + named);
        // sample names to check PDB
        int shown = 0;
        for (Function f : funcs) {
            String n = f.getName();
            if (!n.startsWith("FUN_")) { pwLog.println("  named sample: " + f.getEntryPoint() + " " + n); if (++shown >= 60) break; }
        }

        // ---- 2. entry points ----
        SymbolTable st = prog.getSymbolTable();
        AddressIterator extIt = st.getExternalEntryPointIterator();
        while (extIt.hasNext()) {
            Address a = extIt.next();
            Function f = fm.getFunctionAt(a);
            pwLog.println("[EntryPoint] " + a + " " + (f != null ? f.getName() : "?"));
        }

        // ---- 3. xrefs to all imported symbols ----
        // gather all external symbols
        Set<String> interesting = new HashSet<>();
        List<Symbol> extSyms = new ArrayList<>();
        SymbolIterator si = st.getAllSymbols(true);
        while (si.hasNext()) {
            Symbol s = si.next();
            if (s.getAddress() != null && s.getAddress().isExternalAddress()) extSyms.add(s);
            else if (s.isExternal()) extSyms.add(s);
        }
        // fallback: enumerate namespaces
        if (extSyms.isEmpty()) {
            Iterator<Symbol> it2 = st.getAllSymbols(true);
            while (it2.hasNext()) extSyms.add(it2.next());
        }
        for (Symbol s : extSyms) {
            String nm = s.getName();
            if (nm.equals("<EXTERNAL>")) continue;
            List<Reference> refs = new ArrayList<>();
            ReferenceIterator ri = prog.getReferenceManager().getReferencesTo(s.getAddress());
            while (ri.hasNext()) refs.add(ri.next());
            if (refs.isEmpty()) continue;
            StringBuilder sb = new StringBuilder();
            sb.append("[IMPORT] " + nm + " @" + s.getAddress() + "  refs=" + refs.size() + "\n");
            for (Reference r : refs) {
                Address from = r.getFromAddress();
                Function caller = fm.getFunctionContaining(from);
                sb.append("    from " + from + "  caller=" + (caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?") + " type=" + r.getReferenceType() + "\n");
            }
            pwXref.print(sb);
        }

        // ---- 4. defined pointer data (function pointer tables in globals) ----
        DataIterator di = prog.getListing().getDefinedData(true);
        Memory mem = prog.getMemory();
        while (di.hasNext()) {
            Data d = di.next();
            if (!(d.getDataType() instanceof Pointer)) continue;
            Address dv = d.getAddress();
            // resolve pointed-to function
            Address[] vals = null;
            Object val = d.getValue();
            if (val instanceof Address) vals = new Address[]{(Address) val};
            else if (val instanceof Address[]) vals = (Address[]) val;
            if (vals == null) continue;
            for (Address va : vals) {
                if (va == null) continue;
                Function tgt = fm.getFunctionAt(va);
                if (tgt == null) {
                    tgt = fm.getFunctionContaining(va);
                }
                if (tgt == null) continue;
                // xrefs to the data slot
                List<String> rd = new ArrayList<>();
                ReferenceIterator ri2 = prog.getReferenceManager().getReferencesTo(dv);
                while (ri2.hasNext()) {
                    Reference r = ri2.next();
                    Function cf = fm.getFunctionContaining(r.getFromAddress());
                    rd.add(r.getFromAddress() + "(" + (cf != null ? cf.getName() : "?") + "," + r.getReferenceType() + ")");
                }
                Symbol dsym = prog.getSymbolTable().getPrimarySymbol(dv);
                String ns = (dsym != null && dsym.getParentNamespace() != null) ? dsym.getParentNamespace().getName() : "?";
                pwPtr.println(dv + " [" + ns + "] -> " + tgt.getName() + "@" + tgt.getEntryPoint()
                    + "  datarefs: " + (rd.isEmpty() ? "(none)" : String.join(" ", rd)));
            }
        }

        // ---- 5. decompile all functions ----
        DecompInterface di2 = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        di2.setOptions(opts);
        di2.openProgram(prog);
        int dn = 0;
        for (Function f : funcs) {
            if (f.isThunk() || f.isExternal()) {
                pwDecomp.println("// ==== " + f.getName() + " @" + f.getEntryPoint() + " (thunk/external, skip) ====");
                continue;
            }
            DecompileResults res = di2.decompileFunction(f, 60, monitor);
            pwDecomp.println("// ==================== " + f.getName() + "  @" + f.getEntryPoint() + " ====================");
            if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                pwDecomp.println(res.getDecompiledFunction().getC());
            } else {
                pwDecomp.println("// DECOMP FAILED: " + (res != null ? res.getErrorMessage() : "null"));
            }
            dn++;
        }
        di2.dispose();
        pwLog.println("decompiled: " + dn);

        pwLog.close(); pwFuncs.close(); pwXref.close(); pwPtr.close(); pwDecomp.close();
        println("[DumpAll] done, decompiled " + dn + " functions");
    }

    PrintWriter open(String path) throws IOException {
        return new PrintWriter(new OutputStreamWriter(new FileOutputStream(path), "UTF-8"));
    }
}
