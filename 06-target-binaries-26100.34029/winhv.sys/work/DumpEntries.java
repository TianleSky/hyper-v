import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class DumpEntries extends GhidraScript {
    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/winhv.sys/work/dump-entries.txt";
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));

        println("=== DumpEntries on " + currentProgram.getName() + " ===");
        pw.println("Program: " + currentProgram.getName());
        pw.println("ImageBase: " + currentProgram.getImageBase());
        pw.println("ExecutableFormat: " + currentProgram.getExecutableFormat());

        // 1. External entry points (exports)
        pw.println("\n===== EXTERNAL ENTRY POINTS (exports) =====");
        SymbolTable st = currentProgram.getSymbolTable();
        for (Address a : st.getExternalEntryPointIterator()) {
            Symbol s = st.getPrimarySymbol(a);
            pw.println("  " + a + "  " + (s != null ? s.getName() : "?"));
        }

        // 2. All functions
        FunctionManager fm = currentProgram.getFunctionManager();
        pw.println("\n===== ALL FUNCTIONS =====");
        List<Function> funcs = new ArrayList<>();
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) funcs.add(fi.next());
        pw.println("Count: " + funcs.size());
        for (Function f : funcs) {
            long sz = f.getBody().getNumAddresses();
            pw.println("  " + f.getEntryPoint() + "  [" + sz + " bytes]  " + f.getName());
        }

        // 3. Thunk functions -> callers (import usage)
        pw.println("\n===== THUNKS (imports) AND THEIR CALLERS =====");
        Map<String, List<String>> thunkCallers = new TreeMap<>();
        Set<String> thunkNames = new TreeSet<>();
        for (Function f : funcs) {
            if (f.isThunk()) {
                Function tf = f.getThunkedFunction(true);
                String tn = tf != null ? tf.getName() : f.getName();
                thunkNames.add(tn);
                for (Function c : f.getCallingFunctions(monitor)) {
                    String list = c.getName() + "@" + c.getEntryPoint();
                    List<String> l = thunkCallers.get(tn);
                    if (l == null) { l = new ArrayList<>(); thunkCallers.put(tn, l); }
                    l.add(list);
                }
            }
        }
        for (String tn : thunkNames) {
            pw.println("  " + tn + "  <- " + thunkCallers.getOrDefault(tn, Collections.singletonList("(no callers found)")));
        }

        // 4. Functions referenced from DATA (callback tables / registered pointers)
        pw.println("\n===== FUNCTIONS REFERENCED FROM DATA (potential callback tables) =====");
        ReferenceManager rm = currentProgram.getReferenceManager();
        for (Function f : funcs) {
            ReferenceIterator ri = rm.getReferencesTo(f.getEntryPoint());
            List<String> dataRefs = new ArrayList<>();
            while (ri.hasNext()) {
                Reference r = ri.next();
                if (r.getReferenceType().isData()) {
                    dataRefs.add(r.getFromAddress().toString() + "(" + r.getReferenceType() + ")");
                }
            }
            if (!dataRefs.isEmpty()) {
                pw.println("  " + f.getName() + "@" + f.getEntryPoint() + "  dataRefs: " + dataRefs);
            }
        }

        // 5. Strings
        pw.println("\n===== DEFINED STRINGS =====");
        DataIterator di = currentProgram.getListing().getDefinedData(true);
        while (di.hasNext()) {
            Data d = di.next();
            if (d.hasStringValue()) {
                pw.println("  " + d.getAddress() + "  \"" + d.getValue() + "\"");
            }
        }
        pw.close();
        println("WROTE: " + outPath);
    }
}
