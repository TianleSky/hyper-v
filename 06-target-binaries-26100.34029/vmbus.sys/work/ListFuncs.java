import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import java.io.*;

public class ListFuncs extends GhidraScript {
    public void run() throws Exception {
        PrintWriter out = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream("D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmbus.sys/work/allfuncs.txt"), "UTF-8"));
        FunctionIterator fi = currentProgram.getFunctionManager().getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            out.println(f.getEntryPoint() + "  " + f.getName());
        }
        out.close();
        println("done");
    }
}
