import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class XrefDump extends GhidraScript {
    public void run() throws Exception {
        // args: comma-separated names (substring match, case-insensitive)
        String arg = getScriptArgs().length > 0 ? getScriptArgs()[0] : "";
        if (arg.isEmpty()) { println("usage: XrefDump.java name1,name2,..."); return; }
        FunctionManager fm = currentProgram.getFunctionManager();
        Set<Function> targets = new LinkedHashSet<>();
        for (String want : arg.split(",")) {
            String w = want.trim();
            if (w.isEmpty()) continue;
            String wlow = w.toLowerCase();
            FunctionIterator fi = fm.getFunctions(true);
            while (fi.hasNext()) {
                Function f = fi.next();
                if (f.getName().toLowerCase().contains(wlow)) targets.add(f);
            }
        }
        for (Function f : targets) {
            println("=== " + f.getName() + " @ " + f.getEntryPoint() + " ===");
            for (Function c : f.getCallingFunctions(monitor)) {
                println("  CALLER: " + c.getName() + " @ " + c.getEntryPoint());
            }
            for (Function c : f.getCalledFunctions(monitor)) {
                println("  CALLEE: " + c.getName() + " @ " + c.getEntryPoint());
            }
        }
    }
}
