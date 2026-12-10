import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class DecompAll extends GhidraScript {
    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/winhv.sys/work/decomp-all.txt";
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        di.setOptions(opts);
        di.openProgram(currentProgram);

        FunctionManager fm = currentProgram.getFunctionManager();
        FunctionIterator fi = fm.getFunctions(true);
        int n = 0, fail = 0;
        while (fi.hasNext()) {
            Function f = fi.next();
            n++;
            pw.println("\n////////// " + f.getName() + " @ " + f.getEntryPoint() + " //////////");
            DecompileResults r = di.decompileFunction(f, 60, monitor);
            if (r != null && r.decompileCompleted()) {
                pw.print(r.getDecompiledFunction().getC());
            } else {
                fail++;
                pw.println("!! decompile failed");
            }
        }
        di.dispose();
        pw.close();
        println("WROTE: " + outPath + "  functions=" + n + " failed=" + fail);
    }
}
