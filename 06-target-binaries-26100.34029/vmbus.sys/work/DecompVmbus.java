import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;

public class DecompVmbus extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String outPath = args[0];
        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        di.setOptions(opts);
        di.openProgram(currentProgram);
        StringBuilder sb = new StringBuilder();
        for (int i = 1; i < args.length; i++) {
            Address a = toAddr(args[i]);
            Function f = currentProgram.getFunctionManager().getFunctionAt(a);
            if (f == null) {
                // try containing function
                f = currentProgram.getFunctionManager().getFunctionContaining(a);
            }
            if (f == null) { sb.append("\n!! no function at " + args[i] + "\n"); continue; }
            sb.append("\n\n////////// " + f.getName() + " @ " + f.getEntryPoint() + " (asked " + args[i] + ") //////////\n");
            DecompileResults r = di.decompileFunction(f, 120, monitor);
            if (r != null && r.decompileCompleted())
                sb.append(r.getDecompiledFunction().getC());
            else
                sb.append("!! decompile failed: " + (r != null ? r.getErrorMessage() : "null"));
        }
        di.dispose();
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"))) {
            pw.print(sb);
        }
        println("WROTE: " + outPath);
    }
}
