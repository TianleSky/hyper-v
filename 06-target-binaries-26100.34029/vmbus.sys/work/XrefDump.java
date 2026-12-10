import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;

public class XrefDump extends GhidraScript {
    public void run() throws Exception {
        PrintWriter out = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream("D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmbus.sys/work/xref_out.txt"), "UTF-8"));
        String[] names = getScriptArgs();
        FunctionManager fm = currentProgram.getFunctionManager();
        for (String nm : names) {
            boolean found = false;
            FunctionIterator fi = fm.getFunctions(true);
            while (fi.hasNext()) {
                Function f = fi.next();
                if (!f.getName().equals(nm)) continue;
                found = true;
                out.println("=== " + nm + " @ " + f.getEntryPoint() + " ===");
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(f.getEntryPoint());
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = fm.getFunctionContaining(r.getFromAddress());
                    out.println("  <- " + (caller != null ? caller.getName() + "@" + caller.getEntryPoint() : String.valueOf(r.getFromAddress())) + "  (at " + r.getFromAddress() + ", " + r.getReferenceType() + ")");
                }
            }
            if (!found) out.println("=== " + nm + " === NOT FOUND");
        }
        out.close();
        println("done");
    }
}
