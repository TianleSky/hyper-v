import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import java.io.*;

/** Dump all qword data items in given ranges that point into the image (function or data), with target name. Args: start end [start end ...] */
public class DumpTables extends GhidraScript {
    public void run() throws Exception {
        String outDir = "D:\\Tools\\AI\\Msrc\\hyper-v\\06-target-binaries-26100.34029\\storvsp.sys\\work";
        String[] args = getScriptArgs();
        PrintWriter out = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream(outDir + "\\tables.txt", true), "UTF-8"));
        FunctionManager fm = currentProgram.getFunctionManager();
        Memory mem = currentProgram.getMemory();
        for (int i = 0; i + 1 < args.length; i += 2) {
            long s = Long.parseLong(args[i].replace("0x", ""), 16);
            long e = Long.parseLong(args[i + 1].replace("0x", ""), 16);
            out.println("===== TABLE RANGE " + args[i] + " - " + args[i+1] + " =====");
            long base = currentProgram.getImageBase().getOffset();
            for (long a = s; a + 8 <= e; a += 4) {
                Address addr = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(a, true);
                long v = mem.getLong(addr);
                if (v >= base && v < base + 0x200000) {
                    Address tgt = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(v, true);
                    Function f = fm.getFunctionAt(tgt);
                    Data d = getDataAt(tgt);
                    if (f != null) {
                        out.println("PTR " + addr + " -> " + f.getName() + "@" + tgt);
                    } else if (d != null) {
                        out.println("PTR " + addr + " -> DATA " + d.getPathName());
                    }
                }
            }
        }
        out.close();
        println("DumpTables done -> work\\tables.txt");
    }
}
