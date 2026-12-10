import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;

public class DecompAddr extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length == 0) { println("usage: DecompAddr.java <addr hex,no spaces, comma-separated>"); return; }
        String BASE = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmicvdev.dll/work/";
        new File(BASE + "decomp").mkdirs();
        DecompInterface di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        di.openProgram(currentProgram);
        FunctionManager fm = currentProgram.getFunctionManager();
        for (String a : args) {
            for (String one : a.split(",")) {
                one = one.trim();
                if (one.isEmpty()) continue;
                Address addr = toAddr(one.startsWith("18") ? one : ("18000" + one));
                Function f = fm.getFunctionContaining(addr);
                if (f == null) f = fm.getFunctionAt(addr);
                if (f == null) { println("[MISS] " + one); continue; }
                try {
                    DecompileResults r = di.decompileFunction(f, 120, monitor);
                    String code = (r != null && r.decompileCompleted()) ? r.getDecompiledFunction().getC() : "!! decompile failed";
                    String safe = f.getName().replaceAll("[^A-Za-z0-9_]", "_");
                    if (safe.length() > 90) safe = safe.substring(0, 90);
                    String fn = BASE + "decomp/" + String.format("%08x", f.getEntryPoint().getOffset()) + "_" + safe + ".c";
                    try (PrintWriter pw = new PrintWriter(new FileWriter(fn))) { pw.print(code); }
                    println("[OK] " + String.format("%08x", f.getEntryPoint().getOffset()) + " " + f.getName());
                } catch (Exception e) { println("[ERR] " + one + ": " + e.getMessage()); }
            }
        }
        di.dispose();
    }
}
