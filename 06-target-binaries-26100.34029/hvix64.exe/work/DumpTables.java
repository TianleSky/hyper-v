import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DumpTables extends GhidraScript {
    public void run() throws Exception {
        Program p = currentProgram;
        Memory mem = p.getMemory();
        FunctionManager fm = p.getFunctionManager();
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/hvix64.exe/work/tables.txt";
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));

        Address imgBase = p.getImageBase();
        println("ImageBase=" + imgBase);

        // find .text bounds
        Address textStart = null, textEnd = null;
        MemoryBlock textBlk = mem.getBlock(".text");
        if (textBlk != null) { textStart = textBlk.getStart(); textEnd = textBlk.getEnd(); }
        pw.println("[text] " + textStart + " - " + textEnd);

        // PE entry point
        for (Address a : p.getSymbolTable().getExternalEntryPointIterator()) {
            Function f = fm.getFunctionAt(a);
            pw.println("[PE-EntryPoint] " + a + " " + (f != null ? f.getName() : "?"));
        }

        // total functions
        int nFunc = 0;
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) { fi.next(); nFunc++; }
        pw.println("[TotalFunctions] " + nFunc);

        // scan data sections for runs of pointers into .text (>=6 consecutive)
        String[] blocks = {".rdata", ".data"};
        for (String bn : blocks) {
            MemoryBlock b = mem.getBlock(bn);
            if (b == null) continue;
            Address cur = b.getStart();
            Address end = b.getEnd();
            int run = 0;
            Address runStart = null;
            List<Long> vals = new ArrayList<>();
            while (cur.compareTo(end) <= 0) {
                boolean isCode = false;
                long v = 0;
                try {
                    v = mem.getLong(cur);
                    if (v >= textStart.getOffset() && v <= textEnd.getOffset()) {
                        Address t = toAddr(v);
                        // must be defined instruction start or function start to count
                        Instruction ins = getInstructionAt(t);
                        Function f = fm.getFunctionAt(t);
                        if (ins != null || f != null) isCode = true;
                    }
                } catch (Exception e) { }
                if (isCode) {
                    if (run == 0) runStart = cur;
                    run++;
                    vals.add(v);
                } else {
                    if (run >= 6) {
                        pw.println("[PTRTABLE] " + bn + " @" + runStart + " entries=" + run);
                        for (int i = 0; i < vals.size(); i++) {
                            Address t = toAddr(vals.get(i));
                            Function f = fm.getFunctionAt(t);
                            pw.println("   [" + i + "] " + toAddr(vals.get(i)) + " " + (f != null ? f.getName() : "?"));
                        }
                    }
                    run = 0; vals.clear();
                }
                cur = cur.add(8);
            }
            if (run >= 6) {
                pw.println("[PTRTABLE] " + bn + " @" + runStart + " entries=" + run + " (EOF)");
                for (int i = 0; i < vals.size(); i++) {
                    Address t = toAddr(vals.get(i));
                    Function f = fm.getFunctionAt(t);
                    pw.println("   [" + i + "] " + toAddr(vals.get(i)) + " " + (f != null ? f.getName() : "?"));
                }
            }
        }
        pw.close();
        println("WROTE " + outPath);
    }
}
