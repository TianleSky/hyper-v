import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class ApiXref extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        PrintWriter out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(args[0]), "UTF-8"));
        FunctionManager fm = currentProgram.getFunctionManager();
        for (int i = 1; i < args.length; i++) {
            String t = args[i];
            out.println("--- " + t);
            for (Symbol s : currentProgram.getSymbolTable().getSymbols(t)) {
                if (!s.isExternal()) continue;
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = fm.getFunctionContaining(r.getFromAddress());
                    out.println("    at " + r.getFromAddress() + " in " +
                        (caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?"));
                }
            }
        }
        out.close();
        println("done");
    }
}
