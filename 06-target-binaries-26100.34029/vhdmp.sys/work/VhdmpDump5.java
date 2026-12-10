import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class VhdmpDump5 extends GhidraScript {
    public void run() throws Exception {
        String outDir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vhdmp.sys/work/";
        DecompInterface di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        di.openProgram(currentProgram);
        FunctionManager fm = currentProgram.getFunctionManager();
        String[] targets = {
            "VhdmpiAllocateSurface", "VhdmpiInitializeScsiStateForSurface", "AeAllocateTimer",
            "EnableFlushTimer", "VhdmpiCTLogInitTracking", "VhdmpiAdapterPnp", "VhdmpiExecuteScsiRequestWorkItem"
        };
        StringBuilder sb = new StringBuilder();
        for (String t : targets) {
            List<Symbol> syms = new ArrayList<>();
            currentProgram.getSymbolTable().getSymbols(t).forEachRemaining(syms::add);
            for (Symbol s : syms) {
                Function f = fm.getFunctionAt(s.getAddress());
                if (f == null) continue;
                sb.append("\n////////// ").append(f.getName()).append(" @ ").append(f.getEntryPoint()).append(" //////////\n");
                DecompileResults r = di.decompileFunction(f, 120, monitor);
                sb.append(r != null && r.decompileCompleted() ? r.getDecompiledFunction().getC() : "!! decompile failed\n");
            }
        }
        try (PrintWriter pw = new PrintWriter(new FileWriter(outDir + "handlers4.c"))) { pw.print(sb); }
        println("[wrote] handlers4.c");
        di.dispose();
    }
}
