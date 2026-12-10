import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;

public class DumpAllFunctionsNs extends GhidraScript {
    public void run() throws Exception {
        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmwp.exe/work/functions_ns.txt";
        FunctionManager fm = currentProgram.getFunctionManager();
        PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(out)));
        int n = 0;
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            long sz = f.getBody().getNumAddresses();
            String ns = "";
            Namespace p = f.getParentNamespace();
            if (p != null && p.getID() != Namespace.GLOBAL_NAMESPACE_ID) {
                ns = p.getName(true); // full scoped name
            }
            pw.println(f.getEntryPoint() + "\t" + ns + "\t" + f.getName() + "\t" + sz);
            n++;
        }
        pw.close();
        println("[DumpAllFunctionsNs] total: " + n);
    }
}
