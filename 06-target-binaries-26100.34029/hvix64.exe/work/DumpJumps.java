import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DumpJumps extends GhidraScript {
    public void run() throws Exception {
        Program p = currentProgram;
        Memory mem = p.getMemory();
        FunctionManager fm = p.getFunctionManager();
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream("D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/hvix64.exe/work/jumptables.txt"), "UTF-8"));

        // scan .text for consecutive code pointers (runs >=4)
        MemoryBlock text = mem.getBlock(".text");
        Address cur = text.getStart(); Address end = text.getEnd();
        int run = 0; Address runStart = null; List<Long> vals = new ArrayList<>();
        while (cur.compareTo(end) <= 0) {
            boolean isCode = false; long v = 0;
            try {
                v = mem.getLong(cur);
                if (v >= text.getStart().getOffset() && v <= end.getOffset()) {
                    Address t = toAddr(v);
                    if (getInstructionAt(t) != null || fm.getFunctionAt(t) != null) isCode = true;
                }
            } catch (Exception e) {}
            if (isCode) {
                if (run == 0) runStart = cur;
                run++; vals.add(v);
            } else {
                if (run >= 4) {
                    pw.println("[JUMPTABLE] @" + runStart + " entries=" + run);
                    for (int i = 0; i < vals.size(); i++) {
                        Address t = toAddr(vals.get(i));
                        Function f = fm.getFunctionAt(t);
                        pw.println("   [" + i + "] " + t + " " + (f != null ? f.getName() : "?"));
                    }
                }
                run = 0; vals.clear();
            }
            cur = cur.add(8);
        }
        pw.close();
        println("done");
    }
}
