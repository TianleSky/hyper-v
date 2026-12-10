import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;

public class DecompExtra extends GhidraScript {
    public void run() throws Exception {
        String[] targets = { "180001010", "180001090", "180002a20", "180002a50" };
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        StringBuilder sb = new StringBuilder();
        for (String t : targets) {
            Address a = toAddr(t);
            Function f = currentProgram.getFunctionManager().getFunctionAt(a);
            if (f == null) { sb.append("!! no func @ " + t + "\n"); continue; }
            sb.append("\n////////// " + f.getName() + " @ " + a + " //////////\n");
            DecompileResults r = di.decompileFunction(f, 90, monitor);
            if (r != null && r.decompileCompleted()) sb.append(r.getDecompiledFunction().getC());
            else sb.append("!! decompile failed\n");
        }
        di.dispose();
        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmsifcore.dll/work/decomp_extra.txt";
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(out), "UTF-8"))) { pw.print(sb); }
        println("[DecompExtra] WROTE " + out);
    }
}
