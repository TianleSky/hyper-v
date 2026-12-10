import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.io.*;
import java.util.*;

public class DumpAll extends GhidraScript {
    public void run() throws Exception {
        String base = getScriptArgs().length > 0 ? getScriptArgs()[0]
            : "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmdynmem.dll/work";
        println("========== DumpAll: " + currentProgram.getName() + " ==========");
        println("ImageBase: " + currentProgram.getImageBase());
        println("Format: " + currentProgram.getExecutableFormat());

        FunctionManager fm = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();

        // function stats by source
        Map<SourceType, Integer> bySource = new HashMap<>();
        int total = 0;
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) { Function f = fi.next(); total++; SourceType s = f.getSymbol().getSource(); bySource.merge(s, 1, Integer::sum); }
        println("[STAT] total functions: " + total);
        for (Map.Entry<SourceType, Integer> e : bySource.entrySet())
            println("[STAT] source " + e.getKey() + " = " + e.getValue());

        // exports
        PrintWriter ex = new PrintWriter(new FileWriter(base + "/exports.txt"));
        for (Address a : st.getExternalEntryPointIterator()) {
            Function f = fm.getFunctionAt(a);
            ex.println(a + "\t" + (f != null ? f.getName() : "?"));
        }
        ex.close();

        // all functions tsv
        PrintWriter pw = new PrintWriter(new FileWriter(base + "/functions.tsv"));
        fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            long sz = f.getBody().getNumAddresses();
            pw.println(f.getEntryPoint() + "\t" + sz + "\t" + f.getSymbol().getSource() + "\t" + f.getName());
        }
        pw.close();

        // key-name function list (DynMem / Pipe / Dll / COM / Dispatch)
        String[] keys = {"DynMem", "DynamicMemory", "Pipe", "DllGetClassObject", "DllRegisterServer",
                         "DllCanUnloadNow", "DllUnregisterServer", "Dispatch", "OnMessage", "Vsp",
                         "VSP", "Balloon", "Protocol", "ClassFactory", "CreateInstance", "IClassFactory",
                         "Vid", "Guest", "Restore", "Save"};
        Set<String> seen = new TreeSet<>();
        PrintWriter kf = new PrintWriter(new FileWriter(base + "/keyfuncs.txt"));
        fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            String n = f.getName();
            for (String k : keys) {
                if (n.contains(k)) { String line = f.getEntryPoint() + "\t" + n; if (seen.add(line)) kf.println(line); break; }
            }
        }
        kf.close();

        // memory blocks
        PrintWriter mb = new PrintWriter(new FileWriter(base + "/blocks.txt"));
        for (MemoryBlock b : currentProgram.getMemory().getBlocks())
            mb.println(b.getStart() + " - " + b.getEnd() + "\t" + b.getName() + "\tinit=" + b.isInitialized());
        mb.close();

        println("[DONE] wrote exports.txt functions.tsv keyfuncs.txt blocks.txt");
    }
}
