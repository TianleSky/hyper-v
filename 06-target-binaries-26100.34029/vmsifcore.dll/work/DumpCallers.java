import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.io.*;

public class DumpCallers extends GhidraScript {
    public void run() throws Exception {
        String[] targets = {
            "1800025a0", "180002620", "180002680", "180002860", "1800028a0", "1800028e0",
            "18000a3c0", "18000a400", "180009d40", "180009df0", "180009e30", "18000a640",
            "18000a920", "18000a440", "18000a590", "18000a5d0", "180002560", "180009f80",
            "180008db8",
            "18000b670", "18000c838", "18000c5f8", "18000d8fc", "18000dc28", "18000cb98",
            "18000de7c", "18000ddf0", "18000ac54", "18000abbc",
            "18000bf58", "18000b4c0", "18000bcc8", "18000d778", "18000e0b0"
        };
        StringBuilder sb = new StringBuilder();
        FunctionManager fm = currentProgram.getFunctionManager();
        for (String t : targets) {
            Address a = toAddr(t);
            Function f = fm.getFunctionAt(a);
            if (f == null) { sb.append(t + " !! no func\n"); continue; }
            sb.append(f.getName() + " @ " + a + "\n");
            java.util.Set<Function> callers = f.getCallingFunctions(monitor);
            for (Function c : callers) {
                sb.append("    <- " + c.getName() + " @ " + c.getEntryPoint() + "\n");
            }
            // also data references (table entries)
            var refMgr = currentProgram.getReferenceManager();
            var ri = refMgr.getReferencesTo(a);
            while (ri.hasNext()) {
                var r = ri.next();
                if (r.getReferenceType().isData()) {
                    sb.append("    DATA<- " + r.getFromAddress() + " " + r.getReferenceType() + "\n");
                }
            }
        }
        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmsifcore.dll/work/callers.txt";
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(out), "UTF-8"))) { pw.print(sb); }
        println("[DumpCallers] DONE");
    }
}
