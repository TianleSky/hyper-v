import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DumpDataRefs extends GhidraScript {
    @Override
    public void run() throws Exception {
        FunctionManager fm = currentProgram.getFunctionManager();
        ReferenceManager rm = currentProgram.getReferenceManager();
        Memory mem = currentProgram.getMemory();
        PrintWriter pw = new PrintWriter(new FileWriter("D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmbusr.sys/work/alldatarefs.txt"));
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            if (f.isExternal() || f.isThunk()) continue;
            Address ea = f.getEntryPoint();
            ReferenceIterator ri = rm.getReferencesTo(ea);
            List<String> refs = new ArrayList<>();
            while (ri.hasNext()) {
                Reference r = ri.next();
                if (r.getReferenceType().isCall()) continue;
                Address from = r.getFromAddress();
                Function c = fm.getFunctionContaining(from);
                MemoryBlock b = mem.getBlock(from);
                Symbol s = currentProgram.getSymbolTable().getPrimarySymbol(from);
                refs.add("    at " + from + " blk=" + (b != null ? b.getName() : "?") +
                    " fn=" + (c != null ? c.getName(true) + " @ " + c.getEntryPoint() : "(data)") +
                    (s != null ? " sym=" + s.getName() : "") + " [" + r.getReferenceType() + "]");
            }
            if (!refs.isEmpty()) {
                pw.println(f.getName(true) + " @ " + ea);
                for (String r : refs) pw.println(r);
            }
        }
        pw.close();
        println("[DONE] alldatarefs.txt written");
    }
}
