import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.io.*;
import java.util.*;

public class DisasmSites extends GhidraScript {
    public void run() throws Exception {
        String[] names = {
            "DriverEntry", "VmsNicPxyDeviceControl", "VmsNicPxySwitchRegister",
            "VmsNicPxySetOptionsHandler", "VmsNicPxySetOptionalHandlers",
            "VmsNicPxySendNetBufferLists", "VmsNicPxyReturnNetBufferLists",
            "VmsNicPxyIMInitDevInstance"
        };
        FunctionManager fm = currentProgram.getFunctionManager();
        PrintWriter out = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream("D:\\Tools\\AI\\Msrc\\hyper-v\\06-target-binaries-26100.34029\\VmsProxyHNic.sys\\work\\disasm_sites.txt"), "UTF-8"));
        for (String nm : names) {
            Function f = null;
            Iterator<Function> it = fm.getFunctions(true);
            while (it.hasNext()) { Function g = it.next(); if (g.getName().equals(nm)) { f = g; break; } }
            if (f == null) { out.println("NOT FOUND: " + nm); continue; }
            out.println("=== " + nm + " @ " + f.getEntryPoint() + " ===");
            InstructionIterator ii = currentProgram.getListing().getInstructions(f.getBody(), true);
            while (ii.hasNext()) {
                Instruction ins = ii.next();
                out.println(ins.getAddress() + "  " + ins.toString());
            }
            out.println();
        }
        out.close();
        println("disasm dump done");
    }
}
