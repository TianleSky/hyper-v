import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.io.*;

public class DisasmSmall extends GhidraScript {
    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/winhv.sys/work/disasm-small.txt";
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        String[] addrs = {"0x1c0001a84", "0x1c00014f4", "0x1c0001548", "0x1c0002a00", "0x1c0002c20", "0x1c0012010"};
        for (String a : addrs) {
            Function f = currentProgram.getFunctionManager().getFunctionAt(toAddr(a));
            if (f == null) { pw.println("!! no func @ " + a); continue; }
            pw.println("===== " + f.getName() + " @ " + a + " =====");
            InstructionIterator ii = currentProgram.getListing().getInstructions(f.getBody(), true);
            while (ii.hasNext()) {
                Instruction i = ii.next();
                pw.println("  " + i.getAddress() + "  " + i.toString());
            }
            pw.println();
        }
        pw.close();
        println("WROTE: " + outPath);
    }
}
