import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class Xrefs extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        PrintWriter pw = new PrintWriter(new FileWriter(args[0]));
        for (int i = 1; i < args.length; i++) {
            Address t = toAddr(args[i]);
            Function f = currentProgram.getFunctionManager().getFunctionAt(t);
            pw.println("=== TARGET " + t + " " + (f != null ? f.getName() : "(no func)") + " ===");
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(t);
            while (ri.hasNext()) {
                Reference r = ri.next();
                Address from = r.getFromAddress();
                Function cf = currentProgram.getFunctionManager().getFunctionContaining(from);
                pw.println("  [" + r.getReferenceType() + "] from " + from + " in " +
                    (cf != null ? cf.getName() + " @ " + cf.getEntryPoint() : "(no func)"));
            }
        }
        pw.close();
        println("[DONE] Xrefs");
    }
}
