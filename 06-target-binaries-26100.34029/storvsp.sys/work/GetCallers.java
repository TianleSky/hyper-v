import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

/** For each hex address arg, print all functions that reference it (callers), recursing one level for "callers of callers" flag. */
public class GetCallers extends GhidraScript {
    public void run() throws Exception {
        String outDir = "D:\\Tools\\AI\\Msrc\\hyper-v\\06-target-binaries-26100.34029\\storvsp.sys\\work";
        String[] args = getScriptArgs();
        boolean append = args.length > 0 && args[0].equalsIgnoreCase("APPEND");
        String[] rest = args;
        if (append) { rest = new String[args.length - 1]; System.arraycopy(args, 1, rest, 0, rest.length); }
        PrintWriter out = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream(outDir + "\\callers.txt", append), "UTF-8"));
        FunctionManager fm = currentProgram.getFunctionManager();
        for (String a : rest) {
            String hex = a.toLowerCase().startsWith("0x") ? a.substring(2) : a;
            Address addr = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(hex, true);
            Function f = fm.getFunctionContaining(addr);
            if (f == null) f = fm.getFunctionAt(addr);
            if (f == null) { out.println("// NO FUNCTION AT " + addr); continue; }
            out.println("===== CALLERS OF " + f.getName() + " @ " + f.getEntryPoint() + " =====");
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(f.getEntryPoint());
            TreeSet<String> seen = new TreeSet<>();
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function c = fm.getFunctionContaining(r.getFromAddress());
                String cn = c != null ? c.getName() + "@" + c.getEntryPoint() : "?";
                seen.add("  " + cn + "  (ref at " + r.getFromAddress() + ", " + r.getReferenceType() + ")");
            }
            if (seen.isEmpty()) out.println("  (no refs to entry point; thunk-only?)");
            for (String s : seen) out.println(s);
            out.println();
        }
        out.close();
        println("GetCallers done -> work\\callers.txt");
    }
}
