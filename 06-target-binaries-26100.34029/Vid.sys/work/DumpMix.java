import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

/**
 * Reads commands from work/dump_cmds.txt:
 *   line 1: output file path
 *   rest:   one command per line
 *   F:0xaddr          decompile function at addr
 *   F:0xaddr:<depth>  decompile + transitive callees up to depth (name-filtered, capped)
 *   X:0xaddr          list references FROM addr
 *   M:0xaddr:<len>    hex dump len qwords as ptrs w/ symbol names
 */
public class DumpMix extends GhidraScript {
    public void run() throws Exception {
        String cmdsPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/Vid.sys/work/dump_cmds.txt";
        String outPath = null;
        List<String> cmds = new ArrayList<>();
        try (BufferedReader br = new BufferedReader(new InputStreamReader(new FileInputStream(cmdsPath), "UTF-8"))) {
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty() || line.startsWith("#")) continue;
                if (outPath == null) { outPath = line; continue; }
                cmds.add(line);
            }
        }
        StringBuilder sb = new StringBuilder();
        Program p = currentProgram;
        FunctionManager fm = p.getFunctionManager();
        SymbolTable st = p.getSymbolTable();
        DecompInterface di = new DecompInterface();
        di.openProgram(p);

        Set<Long> done = new HashSet<>();
        int decompBudget = 400;

        for (String cmd : cmds) {
            cmd = cmd.trim();
            if (cmd.isEmpty()) continue;
            String[] parts = cmd.split(":");
            char kind = parts[0].charAt(0);
            long addr = parseHex(parts[1]);
            if (kind == 'F') {
                int depth = parts.length > 2 ? (int) parseHex(parts[2]) : 0;
                decompRec(p, fm, di, toAddr(addr), depth, 0, sb, done, new HashSet<Long>(), decompBudget);
            } else if (kind == 'X') {
                sb.append("\n===== XREFS FROM ").append(toAddr(addr)).append(" =====\n");
                for (Reference r : p.getReferenceManager().getReferencesFrom(toAddr(addr))) {
                    Symbol s = st.getPrimarySymbol(r.getToAddress());
                    sb.append("  -> ").append(r.getToAddress()).append("  ").append(s != null ? s.getName() : "").append("\n");
                }
            } else if (kind == 'M') {
                int len = parts.length > 2 ? (int) parseHex(parts[2]) : 16;
                Memory mem = p.getMemory();
                sb.append("\n===== MEM @ ").append(toAddr(addr)).append(" (").append(len).append(" ptrs) =====\n");
                for (int i = 0; i < len; i++) {
                    Address a = toAddr(addr).add(i * 8L);
                    long v = 0;
                    try { v = mem.getLong(a); } catch (Exception e) { sb.append("  ").append(a).append("  ?ERR\n"); continue; }
                    Address va = toAddr(v);
                    Function f = fm.getFunctionAt(va);
                    Symbol s = st.getPrimarySymbol(va);
                    String name = f != null ? f.getName() : (s != null ? s.getName() : "");
                    sb.append(String.format("  [%02x] %s = %016x  %s%n", i * 8, a, v, name));
                }
            }
        }
        di.dispose();
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"))) {
            pw.print(sb.toString());
        }
        println("WROTE: " + outPath + " (" + sb.length() + " chars, " + done.size() + " funcs)");
    }

    void decompRec(Program p, FunctionManager fm, DecompInterface di, Address a, int depth, int cur,
                   StringBuilder sb, Set<Long> done, Set<Long> queued, int budget) {
        if (cur > depth || done.size() >= budget) return;
        Function f = fm.getFunctionAt(a);
        if (f == null) f = getFunctionContaining(a);
        if (f == null) return;
        long ep = f.getEntryPoint().getOffset();
        if (done.contains(ep)) return;
        done.add(ep);
        sb.append("\n////////// ").append(f.getName()).append(" @ ").append(f.getEntryPoint()).append(" //////////\n");
        DecompileResults r = di.decompileFunction(f, 120, monitor);
        if (r != null && r.decompileCompleted()) sb.append(r.getDecompiledFunction().getC());
        else sb.append("!! decompile failed\n");
        if (cur == depth) return;
        for (Function c : f.getCalledFunctions(monitor)) {
            long cep = c.getEntryPoint().getOffset();
            if (done.contains(cep)) continue;
            String cn = c.getName();
            // keep driver code, skip library/ETW noise
            if (!(cn.startsWith("Vid") || cn.startsWith("Vsmm") || cn.startsWith("Hpl") || cn.startsWith("Hplext") ||
                  cn.startsWith("FUN_") || cn.startsWith("Hvi") || cn.startsWith("Vm") || cn.startsWith("Crypt"))) continue;
            if (c.isThunk() || c.isExternal()) continue;
            decompRec(p, fm, di, c.getEntryPoint(), depth, cur + 1, sb, done, queued, budget);
        }
    }

    long parseHex(String s) {
        s = s.trim().toLowerCase();
        if (s.startsWith("0x")) s = s.substring(2);
        return Long.parseLong(s, 16);
    }
}
