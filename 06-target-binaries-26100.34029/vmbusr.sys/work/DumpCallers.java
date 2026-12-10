import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DumpCallers extends GhidraScript {
    @Override
    public void run() throws Exception {
        FunctionManager fm = currentProgram.getFunctionManager();
        ReferenceManager rm = currentProgram.getReferenceManager();
        PrintWriter pw = new PrintWriter(new FileWriter("D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmbusr.sys/work/callers.txt"));
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            if (f.isExternal() || f.isThunk()) continue;
            Map<String, String> callers = new TreeMap<>();
            ReferenceIterator ri = rm.getReferencesTo(f.getEntryPoint());
            while (ri.hasNext()) {
                Reference r = ri.next();
                if (!r.getReferenceType().isCall()) continue;
                Function c = fm.getFunctionContaining(r.getFromAddress());
                if (c == null) continue;
                String key = c.getName(true) + " @ " + c.getEntryPoint();
                callers.put(key, callers.getOrDefault(key, "") + "," + r.getFromAddress());
            }
            StringBuilder sb = new StringBuilder();
            sb.append(f.getName(true)).append(" @ ").append(f.getEntryPoint()).append("  <-");
            if (callers.isEmpty()) sb.append(" NONE");
            int n = 0;
            for (Map.Entry<String, String> e : callers.entrySet()) {
                if (++n > 15) { sb.append(" ...(").append(callers.size()).append(" total)"); break; }
                sb.append(" [").append(e.getKey()).append(" at").append(e.getValue()).append("]");
            }
            pw.println(sb);
        }
        pw.close();
        println("[DONE] callers.txt written");
    }
}
