import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DumpGfids extends GhidraScript {
    public void run() throws Exception {
        Program p = currentProgram;
        Memory mem = p.getMemory();
        FunctionManager fm = p.getFunctionManager();
        String[] args = getScriptArgs();
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream(args.length > 0 && !args[0].isEmpty() ? args[0] : "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/hvix64.exe/work/gfids.txt"), "UTF-8"));
        // 1. GFIDS section
        MemoryBlock gf = mem.getBlock("GFIDS");
        if (gf != null) {
            Address cur = gf.getStart();
            int n = 0;
            while (cur.compareTo(gf.getEnd()) <= 0) {
                long v = mem.getLong(cur);
                Address t = toAddr(v);
                Function f = fm.getFunctionAt(t);
                pw.println("[GFIDS] " + t + " " + (f != null ? f.getName() : "?"));
                cur = cur.add(8); n++;
            }
            pw.println("[GFIDS-count] " + n);
        }
        // 2. indirect calls (call reg / call [mem])
        InstructionIterator it = p.getListing().getInstructions(true);
        Map<String,Integer> counts = new TreeMap<>();
        while (it.hasNext()) {
            Instruction ins = it.next();
            String m = ins.getMnemonicString().toLowerCase();
            if (m.equals("call") && ins.getFlows().length == 0 && ins.getReferencesFrom().length == 0) {
                Function f = getFunctionContaining(ins.getAddress());
                pw.println("[INDCALL] " + ins.getAddress() + " " + ins.toString() + "  in " + (f != null ? f.getName() + "@" + f.getEntryPoint() : "?"));
                counts.merge(f != null ? f.getName() + "@" + f.getEntryPoint() : "?", 1, Integer::sum);
            }
        }
        pw.println("[INDCALL-func-counts]");
        for (Map.Entry<String,Integer> e : counts.entrySet())
            if (e.getValue() >= 3) pw.println("   " + e.getKey() + " x" + e.getValue());
        pw.close();
        println("done");
    }
}
