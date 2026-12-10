import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class DecompAll extends GhidraScript {
    public void run() throws Exception {
        String outPath = getScriptArgs().length > 0 ? getScriptArgs()[0]
            : "D:\\Tools\\AI\\Msrc\\hyper-v\\06-target-binaries-26100.34029\\VmsProxyHNic.sys\\work\\decomp_all.c";
        PrintWriter out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));

        DecompileOptions opts = new DecompileOptions();
        DecompInterface di = new DecompInterface();
        di.setOptions(opts);
        di.openProgram(currentProgram);

        FunctionManager fm = currentProgram.getFunctionManager();
        FunctionIterator fi = fm.getFunctions(true);
        int n = 0;
        while (fi.hasNext()) {
            Function f = fi.next();
            String name = f.getName();
            // only driver functions + entry (skip WPP_RECORDER / CRT / mem*)
            if (!name.startsWith("VmsNicPxy") && !name.equals("DriverEntry")
                && !name.equals("entry") && !name.startsWith("Wpp") && !name.startsWith("WppClassic")) {
                continue;
            }
            DecompileResults res = di.decompileFunction(f, 60, monitor);
            out.println("/***********************************************");
            out.println(" * " + f.getEntryPoint() + "  " + name + "  (" + f.getBody().getNumAddresses() + " bytes)");
            out.println(" ***********************************************/");
            if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                out.println(res.getDecompiledFunction().getC());
            } else {
                out.println("// DECOMP FAILED: " + (res != null ? res.getErrorMessage() : "null"));
            }
            out.println();
            n++;
        }
        out.close();
        println("Decompiled " + n + " functions to " + outPath);
    }
}
