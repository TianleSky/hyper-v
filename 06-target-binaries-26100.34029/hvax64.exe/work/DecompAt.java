import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class DecompAt extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String outDir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/hvax64.exe/work/";
        new File(outDir + "dec").mkdirs();
        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        di.setOptions(opts);
        di.openProgram(currentProgram);
        for (String arg : args) {
            Address a = toAddr(arg.trim().replace("0x", ""));
            Function f = currentProgram.getFunctionManager().getFunctionContaining(a);
            if (f == null) { println("NOFUNC containing " + a); continue; }
            Address ep = f.getEntryPoint();
            String fname = f.getName();
            DecompileResults r = di.decompileFunction(f, 120, monitor);
            String c = (r != null && r.decompileCompleted()) ? r.getDecompiledFunction().getC() : "!! decompile failed";
            File out = new File(outDir + "dec/" + fname + "_" + ep + ".c");
            try (PrintWriter pw = new PrintWriter(out, "UTF-8")) { pw.print(c); }
            println("DEC " + fname + " @ " + ep + " size=0x" +
                Long.toHexString(f.getBody().getNumAddresses()) + " -> " + out.getName() + " len=" + c.length());
        }
        di.dispose();
    }
}
