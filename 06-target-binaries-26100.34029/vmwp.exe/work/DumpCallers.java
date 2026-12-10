import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DumpCallers extends GhidraScript {
    public void run() throws Exception {
        String in = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmwp.exe/work/entry_candidates.txt";
        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmwp.exe/work/callers.txt";
        FunctionManager fm = currentProgram.getFunctionManager();
        PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(out)));
        BufferedReader br = new BufferedReader(new FileReader(in));
        String line;
        while ((line = br.readLine()) != null) {
            line = line.trim();
            if (line.isEmpty() || line.startsWith("#")) continue;
            String[] parts = line.split("\t");
            Address a = toAddr(parts[0]);
            Function f = fm.getFunctionAt(a);
            pw.println("\n### candidate " + parts[0] + "  " + (f != null ? f.getName() : "<no func>") + (parts.length > 1 ? "  [" + parts[1] + "]" : ""));
            if (f == null) continue;
            Set<Function> callers = new TreeSet<>((x, y) -> x.getEntryPoint().compareTo(y.getEntryPoint()));
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(f.getEntryPoint());
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function c = fm.getFunctionContaining(r.getFromAddress());
                if (c != null && !c.equals(f)) callers.add(c);
            }
            if (callers.isEmpty()) pw.println("  callers: NONE (top of dispatch)");
            for (Function c : callers) {
                pw.println("  caller: " + c.getName() + " @ " + c.getEntryPoint());
            }
        }
        br.close();
        pw.close();
        println("[DumpCallers] wrote " + out);
    }
}
