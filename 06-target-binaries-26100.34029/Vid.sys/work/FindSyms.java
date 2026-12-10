import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

/**
 * Reads queries from work/sym_queries.txt (one symbol name per line).
 * For each: prints address(es), xrefs TO with caller, decompile (if function), 8 qwords dump.
 */
public class FindSyms extends GhidraScript {
    public void run() throws Exception {
        String qPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/Vid.sys/work/sym_queries.txt";
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/Vid.sys/work/findsyms.txt";
        List<String> names = new ArrayList<>();
        try (BufferedReader br = new BufferedReader(new InputStreamReader(new FileInputStream(qPath), "UTF-8"))) {
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (!line.isEmpty() && !line.startsWith("#")) names.add(line);
            }
        }
        Program p = currentProgram;
        FunctionManager fm = p.getFunctionManager();
        SymbolTable st = p.getSymbolTable();
        DecompInterface di = new DecompInterface();
        di.openProgram(p);
        StringBuilder sb = new StringBuilder();
        for (String name : names) {
            sb.append("\n############ ").append(name).append(" ############\n");
            List<Symbol> syms = new ArrayList<>();
            st.getSymbols(name).forEachRemaining(syms::add);
            if (syms.isEmpty()) { sb.append("[NOT FOUND]\n"); continue; }
            for (Symbol s : syms) {
                sb.append("ADDR: ").append(s.getAddress()).append(" (").append(s.getSymbolType()).append(")\n");
                ReferenceIterator ri = p.getReferenceManager().getReferencesTo(s.getAddress());
                int cnt = 0;
                while (ri.hasNext() && cnt++ < 25) {
                    Reference r = ri.next();
                    Function caller = fm.getFunctionContaining(r.getFromAddress());
                    sb.append("  XREF<- ").append(caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?")
                      .append(" at ").append(r.getFromAddress()).append("\n");
                }
                Function f = fm.getFunctionAt(s.getAddress());
                if (f != null) {
                    DecompileResults r = di.decompileFunction(f, 120, monitor);
                    if (r != null && r.decompileCompleted()) sb.append("--- decompile ---\n").append(r.getDecompiledFunction().getC());
                    else sb.append("--- decompile failed ---\n");
                } else {
                    Memory mem = p.getMemory();
                    sb.append("--- data qwords ---\n");
                    for (int i = 0; i < 12; i++) {
                        Address a = s.getAddress().add(i * 8L);
                        long v;
                        try { v = mem.getLong(a); } catch (Exception e) { sb.append("  ERR\n"); break; }
                        Address va = toAddr(v);
                        Function vf = fm.getFunctionAt(va);
                        Symbol vs = st.getPrimarySymbol(va);
                        String n = vf != null ? vf.getName() : (vs != null ? vs.getName() : "");
                        sb.append(String.format("  [%02x] %s = %016x  %s%n", i * 8, a, v, n));
                    }
                }
            }
        }
        di.dispose();
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"))) {
            pw.print(sb.toString());
        }
        println("WROTE: " + outPath + " (" + sb.length() + " chars)");
    }
}
