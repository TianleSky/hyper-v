import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class Xrefs extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        FunctionManager fm = currentProgram.getFunctionManager();
        for (String arg : args) {
            Address a = toAddr(arg.trim().replace("0x", ""));
            println("XREFS TO " + a);
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(a);
            Set<String> seen = new HashSet<>();
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function caller = fm.getFunctionContaining(r.getFromAddress());
                String line = "  from " + r.getFromAddress() + " type=" + r.getReferenceType() +
                    (caller != null ? " in " + caller.getName() + "@" + caller.getEntryPoint() : "");
                if (seen.add(line)) println(line);
            }
            // also callers via getCallingFunctions
            Function f = fm.getFunctionAt(a);
            if (f != null) {
                Set<Function> callers = f.getCallingFunctions(monitor);
                for (Function c : callers) println("  caller-fn " + c.getName() + "@" + c.getEntryPoint());
            }
        }
    }
}
