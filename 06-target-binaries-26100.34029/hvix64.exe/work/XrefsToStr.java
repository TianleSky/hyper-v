import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;

public class XrefsToStr extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream(args[0], true), "UTF-8"));
        for (int i = 1; i < args.length; i++) {
            Address a = toAddr(args[i]);
            pw.println("=== XREFS TO " + a + " ===");
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(a);
            boolean any = false;
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function f = getFunctionContaining(r.getFromAddress());
                pw.println("   from " + r.getFromAddress() + " in " + (f != null ? f.getName() + "@" + f.getEntryPoint() : "?"));
                any = true;
            }
            if (!any) {
                // string may not have refs because Ghidra defined it mid-string; try searching for the byte pattern in .text via memory scan
                pw.println("   (no direct refs)");
            }
        }
        pw.close();
        println("done");
    }
}
