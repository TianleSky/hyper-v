import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.io.*;

public class DumpAllFunctions extends GhidraScript {
    public void run() throws Exception {
        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmwp.exe/work/functions.txt";
        FunctionManager fm = currentProgram.getFunctionManager();
        PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(out)));
        int n = 0;
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            long sz = f.getBody().getNumAddresses();
            pw.println(f.getEntryPoint() + "\t" + f.getName() + "\t" + sz);
            n++;
        }
        pw.close();
        println("[DumpAllFunctions] total functions: " + n);
        println("[DumpAllFunctions] PDB loaded check (sample names):");
        int sample = 0;
        fi = fm.getFunctions(true);
        while (fi.hasNext() && sample < 15) {
            println("  " + fi.next().getName());
            sample++;
        }
    }
}
