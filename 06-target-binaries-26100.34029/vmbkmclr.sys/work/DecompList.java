import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class DecompList extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        // args[0] = output file, args[1..] = function entry addresses (hex, no 0x) or names
        String outPath = args[0];
        PrintWriter out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        di.setOptions(opts);
        di.openProgram(currentProgram);

        for (int i = 1; i < args.length; i++) {
            String a = args[i];
            Function f = null;
            if (a.matches("[0-9a-fA-F]+") && a.length() >= 6) {
                Address addr = currentProgram.getAddressFactory().getAddress(a);
                f = currentProgram.getFunctionManager().getFunctionAt(addr);
                if (f == null) f = getFunctionContaining(addr);
            } else {
                f = currentProgram.getFunctionManager().getFunctions(true).next() != null ? null : null;
                SymbolTable st = currentProgram.getSymbolTable();
                List<Symbol> syms = new ArrayList<>();
                st.getSymbols(a).forEachRemaining(syms::add);
                for (Symbol s : syms) { if (s.isExternal()) continue; f = currentProgram.getFunctionManager().getFunctionAt(s.getAddress()); if (f != null) break; }
            }
            if (f == null) { out.println("// ==== NOT FOUND: " + a + " ===="); continue; }
            out.println("// ==================== " + f.getName() + " @ " + f.getEntryPoint() + " ====================");
            DecompileResults res = di.decompileFunction(f, 90, monitor);
            if (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null) {
                out.println(res.getDecompiledFunction().getC());
            } else {
                out.println("// DECOMPILE FAILED: " + (res != null ? res.getErrorMessage() : "null"));
            }
            out.println();
        }
        di.dispose();
        out.close();
        println("DecompList done -> " + outPath);
    }
}
