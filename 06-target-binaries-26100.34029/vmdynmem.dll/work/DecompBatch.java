import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class DecompBatch extends GhidraScript {
    public void run() throws Exception {
        // args: outdir followed by addr:tag addr:tag ...
        String[] args = getScriptArgs();
        String outdir = args[0];
        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        di.setOptions(opts);
        di.openProgram(currentProgram);

        for (int i = 1; i < args.length; i++) {
            String[] parts = args[i].split(":");
            Address a = toAddr(parts[0]);
            String tag = parts.length > 1 ? parts[1] : ("fun_" + parts[0]);
            Function f = currentProgram.getFunctionManager().getFunctionAt(a);
            if (f == null) {
                f = getFunctionContaining(a);
            }
            StringBuilder sb = new StringBuilder();
            if (f == null) {
                sb.append("!! no function at " + a + "\n");
            } else {
                sb.append("////////// " + f.getName() + " @ " + f.getEntryPoint() + " (size=" + f.getBody().getNumAddresses() + ") //////////\n");
                DecompileResults r = di.decompileFunction(f, 120, monitor);
                if (r != null && r.decompileCompleted()) sb.append(r.getDecompiledFunction().getC());
                else sb.append("!! decompile failed: " + (r != null ? r.getErrorMessage() : "null") + "\n");
            }
            try (PrintWriter pw = new PrintWriter(new FileWriter(outdir + "/dec_" + tag + ".c"))) { pw.print(sb); }
            println("decompiled " + tag + " -> " + f);
        }
        di.dispose();
        println("[DONE] DecompBatch");
    }
}
