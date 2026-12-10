import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class XrefWalk extends GhidraScript {
    void walk(Function f, int depth, int maxDepth, Set<String> seen, PrintWriter pw) {
        if (depth > maxDepth) return;
        Set<Function> callers = f.getCallingFunctions(monitor);
        for (Function cf : callers) {
            String key = cf.getEntryPoint().toString() + ">" + f.getEntryPoint();
            if (seen.contains(key)) continue;
            seen.add(key);
            pw.println("  ".repeat(depth) + "CALLER " + cf.getName() + " @ " + cf.getEntryPoint() + "  -> " + f.getName() + " @" + f.getEntryPoint());
            walk(cf, depth + 1, maxDepth, seen, pw);
        }
    }
    public void run() throws Exception {
        String[] args = getScriptArgs();
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream(args[0], true), "UTF-8"));
        for (int i = 1; i < args.length; i++) {
            Address a = toAddr(args[i]);
            Function f = getFunctionContaining(a);
            if (f == null) { pw.println("!! no func containing " + args[i]); continue; }
            pw.println("=== XREFS OF " + f.getName() + " @ " + f.getEntryPoint() + " (asked " + args[i] + ") ===");
            walk(f, 0, 2, new HashSet<>(), pw);
        }
        pw.close();
        println("done");
    }
}
