import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;

public class DecompEntry extends GhidraScript {
    public void run() throws Exception {
        String[] targets = {"0x1c001d380", "0x1c001d71c", "0x1c001c720"};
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
        String out = "D:/Tools/AI/Msrc/hyper-v/05入口清单/storvsp-通道初始化反编译.txt";
        try (PrintWriter pw = new PrintWriter(new FileWriter(out))) { pw.print(sb); }
        println("WROTE: " + out);
    }
}
