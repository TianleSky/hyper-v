import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class VhdmpDump4 extends GhidraScript {
    DecompInterface di;

    String decomp(Function f) {
        DecompileResults r = di.decompileFunction(f, 120, monitor);
        return r != null && r.decompileCompleted() ? r.getDecompiledFunction().getC() : "!! decompile failed\n";
    }

    public void run() throws Exception {
        String outDir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vhdmp.sys/work/";
        di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        di.openProgram(currentProgram);
        FunctionManager fm = currentProgram.getFunctionManager();

        // ---- xrefs to registration / dispatch related imports and globals ----
        String[] importNames = {
            "IoWMIRegistrationControl","PcwRegister","PsCreateSystemThread","IoCsqInitializeEx",
            "KeInitializeDpc","ExSetTimer","KeSetTimer","KeInitializeTimer","IoCreateDevice",
            "IoCreateSymbolicLink","ExQueueWorkItem","IoSetCompletionRoutine",
            "ExInitializeLookasideListEx","IoInvalidateDeviceRelations"
        };
        PrintWriter px = new PrintWriter(new FileWriter(outDir + "xrefs_reg.txt"));
        SymbolTable st = currentProgram.getSymbolTable();
        for (String t : importNames) {
            List<Symbol> syms = new ArrayList<>();
            st.getSymbols(t).forEachRemaining(syms::add);
            if (syms.isEmpty()) { px.println("[missing] " + t); continue; }
            for (Symbol s : syms) {
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = fm.getFunctionContaining(r.getFromAddress());
                    px.println("[XREF] " + t + " @ " + r.getFromAddress() + " <- " +
                        (caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?"));
                }
            }
        }
        // StorportIrpHandler + other interesting globals
        for (String g : new String[]{"StorportIrpHandler","VhdmpControlExtension","VhdmpAdapterExtension","VhdScsiDispatchTable","IsoScsiDispatchTable"}) {
            List<Symbol> syms = new ArrayList<>();
            st.getSymbols(g).forEachRemaining(syms::add);
            for (Symbol s : syms) px.println("[SYMBOL] " + g + " @ " + s.getAddress());
        }
        px.close();
        println("[wrote] xrefs_reg.txt");

        // ---- decompile remaining registration sites ----
        String[] targets = {
            "VhdmpHwStateChangeCallback","VhdmpiIsoAsyncNotify","VhdmpQuerySymbolicLink",
            "VhdmpiInitializeThreadPool","VhdmpiInitializeSrbExtensionWorkQueues",
            "VhdmpiInitializePrefetchEngine","VhdmpiDecoupleVirtualDiskSurface",
            "VhdmpiReportLoopbackSurfaceAndQueueIrp","VhdmpiAdapterPnp","VhdmpiUnitPnp",
            "VhdmpiFreeAdapterResources","VhdmpInitializeTracing","VhdmpCleanupTracing",
            "VhdmpiNonPnpCreateDevice","VhdmpiCreateNonPnpDevice","VhdmpQueryDeviceInformation",
            "VhdmpiSurfaceVirtualDisk"
        };
        StringBuilder sb = new StringBuilder();
        for (String t : targets) {
            List<Symbol> syms = new ArrayList<>();
            st.getSymbols(t).forEachRemaining(syms::add);
            boolean found = false;
            for (Symbol s : syms) {
                Function f = fm.getFunctionAt(s.getAddress());
                if (f == null) continue;
                found = true;
                sb.append("\n////////// ").append(f.getName()).append(" @ ").append(f.getEntryPoint()).append(" //////////\n");
                sb.append(decomp(f));
            }
            if (!found) sb.append("\n!! NOT FOUND: ").append(t).append("\n");
        }
        try (PrintWriter pw = new PrintWriter(new FileWriter(outDir + "handlers3.c"))) { pw.print(sb); }
        println("[wrote] handlers3.c");
        di.dispose();
    }
}
