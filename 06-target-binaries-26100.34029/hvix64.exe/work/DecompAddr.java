import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class DecompAddr extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String outPath = args[0];
        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        opts.setMaxInstructions(200000);
        di.setOptions(opts);
        di.openProgram(currentProgram);
        FunctionManager fm = currentProgram.getFunctionManager();
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        for (int i = 1; i < args.length; i++) {
            try {
                Address a = toAddr(args[i]);
                Function f = null;
                try { f = fm.getFunctionAt(a); } catch (Exception e) { println("getFunctionAt err " + e); }
                if (f == null) { try { f = getFunctionContaining(a); } catch (Exception e) { println("containing err " + e); } }
                if (f == null) {
                    // try to disassemble at address and create function
                    disassemble(a);
                    f = createFunction(a, null);
                }
                if (f == null) { pw.println("!! no function @ " + a); continue; }
                pw.println("\n////////// " + f.getName() + " @ " + f.getEntryPoint() + " (asked " + a + ") //////////");
                DecompileResults r = di.decompileFunction(f, 180, monitor);
                if (r != null && r.decompileCompleted())
                    pw.println(r.getDecompiledFunction().getC());
                else pw.println("!! decompile failed: " + (r != null ? r.getErrorMessage() : "null"));
            } catch (Exception ex) {
                pw.println("!! error on " + args[i] + ": " + ex);
            }
        }
        di.dispose();
        pw.close();
        println("WROTE " + outPath);
    }
}
