import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DisasmRange extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream(args[0], true), "UTF-8"));
        for (int i = 1; i + 1 < args.length; i += 2) {
            Address start = toAddr(args[i]);
            Address end = toAddr(args[i+1]);
            disassemble(start);
            Address cur = start;
            pw.println("\n==== DISASM " + start + " - " + end + " ====");
            while (cur.compareTo(end) < 0) {
                Instruction ins = getInstructionAt(cur);
                if (ins == null) { pw.println(cur + "  ??"); cur = cur.add(1); continue; }
                StringBuilder refs = new StringBuilder();
                Reference[] rs = ins.getReferencesFrom();
                for (Reference r : rs) refs.append(" -> " + r.getToAddress());
                Function f = getFunctionContaining(cur);
                pw.println(ins.getAddress() + "  " + ins.getMnemonicString() + " " + ins.toString().substring(ins.getMnemonicString().length()) + refs + (f != null && cur.equals(f.getEntryPoint()) ? "   [FUNC " + f.getName() + "]" : ""));
                cur = cur.add(ins.getLength());
            }
        }
        pw.close();
        println("done");
    }
}
