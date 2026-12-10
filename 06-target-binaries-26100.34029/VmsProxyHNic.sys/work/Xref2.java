import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class Xref2 extends GhidraScript {
    public void run() throws Exception {
        FunctionManager fm = currentProgram.getFunctionManager();
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            String n = f.getName();
            if (!n.startsWith("VmsNicPxy")) continue;
            List<String> refs = new ArrayList<>();
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(f.getEntryPoint());
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function caller = fm.getFunctionContaining(r.getFromAddress());
                refs.add((caller != null ? caller.getName() : "?") + "@" + r.getFromAddress() + ":" + r.getReferenceType());
            }
            println("[REFS] " + n + "  <-  " + refs);
        }
    }
}
