import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

/** Decompile functions given as hex address args (e.g. 1c00031f0 or 0x1c00031f0). Appends to work\decomp_out.txt */
public class Decomp extends GhidraScript {
    public void run() throws Exception {
        String outDir = "D:\\Tools\\AI\\Msrc\\hyper-v\\06-target-binaries-26100.34029\\storvsp.sys\\work";
        boolean append = true;
        String[] args = getScriptArgs();
        if (args.length > 0 && args[0].equalsIgnoreCase("OVERWRITE")) {
            append = false;
            String[] rest = new String[args.length - 1];
            System.arraycopy(args, 1, rest, 0, rest.length);
            args = rest;
        } else if (args.length > 0 && args[0].equalsIgnoreCase("APPEND")) {
            String[] rest = new String[args.length - 1];
            System.arraycopy(args, 1, rest, 0, rest.length);
            args = rest;
        }
        PrintWriter out = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream(outDir + "\\decomp_out.txt", append), "UTF-8"));

        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        opts.setMaxWidth(110);
        di.setOptions(opts);
        di.openProgram(currentProgram);

        for (String a : args) {
            String hex = a.toLowerCase().startsWith("0x") ? a.substring(2) : a;
            Address addr = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(hex, true);
            Function f = getFunctionContaining(addr);
            if (f == null) f = getFunctionAt(addr);
            if (f == null) {
                out.println("// ===== NO FUNCTION AT " + addr + " =====");
                continue;
            }
            out.println("// ===== FUNCTION " + f.getName() + " @ " + f.getEntryPoint() + " (requested " + addr + ") =====");
            DecompileResults res = di.decompileFunction(f, 120, monitor);
            if (res != null && res.decompileCompleted()) {
                out.println(res.getDecompiledFunction().getC());
            } else {
                out.println("// decompile FAILED: " + (res != null ? res.getErrorMessage() : "null"));
            }
            out.println();
        }
        di.dispose();
        out.close();
        println("Decomp done -> work\\decomp_out.txt");
    }
}
