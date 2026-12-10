import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;

public class DecompExports extends GhidraScript {
    public void run() throws Exception {
        String[] targets = {
            "0x1800013c0", "0x180001f20", "0x180001f40", "0x180001f8c",
            "0x180001fc0", "0x180002000", "0x180002040"
        };
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        StringBuilder sb = new StringBuilder();
        for (String t : targets) {
            Address a = toAddr(t);
            Function f = currentProgram.getFunctionManager().getFunctionAt(a);
            if (f == null) { sb.append("!! no func @ " + t + "\n"); continue; }
            sb.append("\n////////// " + f.getName() + " @ " + a + " //////////\n");
            DecompileResults r = di.decompileFunction(f, 90, monitor);
            if (r != null && r.decompileCompleted())
                sb.append(r.getDecompiledFunction().getC());
            else sb.append("!! decompile failed\n");
        }
        di.dispose();
        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmsifproxystub.dll/work/exports_decomp.txt";
        try (PrintWriter pw = new PrintWriter(new FileWriter(out))) { pw.print(sb); }
        println("WROTE: " + out);
    }
}
