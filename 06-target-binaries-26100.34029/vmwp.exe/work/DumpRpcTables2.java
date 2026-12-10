import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.io.*;

public class DumpRpcTables2 extends GhidraScript {
    public void run() throws Exception {
        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmwp.exe/work/rpc_tables2.txt";
        FunctionManager fm = currentProgram.getFunctionManager();
        Memory mem = currentProgram.getMemory();
        PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(out)));
        long base = currentProgram.getImageBase().getOffset();

        pw.println("========== RVA array at 0x140277770 (200 x 4-byte) ==========");
        Address a = toAddr("140277770");
        for (int i = 0; i < 200; i++) {
            int v;
            try { v = mem.getInt(a.add(i * 4L)); } catch (Exception e) { break; }
            if (v == 0) { pw.println("[" + i + "] 0 (end)"); break; }
            Address fa = toAddr(base + (v & 0xffffffffL));
            Function f = fm.getFunctionAt(fa);
            pw.println("[" + i + "] rva=0x" + Integer.toHexString(v) + " -> " + (f != null ? f.getName() + " @ " + f.getEntryPoint() : "0x" + Long.toHexString(fa.getOffset())));
        }

        pw.println("\n========== RVA array scan around 0x1402776xx (context, 64 x 4-byte from 0x140277700) ==========");
        a = toAddr("140277700");
        for (int i = 0; i < 64; i++) {
            int v;
            try { v = mem.getInt(a.add(i * 4L)); } catch (Exception e) { break; }
            if (v == 0) { pw.println("[" + i + "] 0"); continue; }
            if (v > 0x1000 && v < 0x1000000) {
                Address fa = toAddr(base + (v & 0xffffffffL));
                Function f = fm.getFunctionAt(fa);
                pw.println("[" + i + "] rva=0x" + Integer.toHexString(v) + " -> " + (f != null ? f.getName() + " @ " + f.getEntryPoint() : "0x" + Long.toHexString(fa.getOffset())));
            } else {
                pw.println("[" + i + "] 0x" + Integer.toHexString(v));
            }
        }

        pw.close();
        println("[DumpRpcTables2] wrote " + out);
    }
}
