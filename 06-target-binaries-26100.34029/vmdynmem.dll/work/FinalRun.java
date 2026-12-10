import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class FinalRun extends GhidraScript {
    Memory mem; FunctionManager fm; SymbolTable st; DecompInterface di; String outdir;

    void decompTo(Address a, String tag) throws Exception {
        Function f = fm.getFunctionAt(a);
        if (f == null) f = getFunctionContaining(a);
        if (f == null) { println("!! no func at " + a + " for " + tag); return; }
        StringBuilder sb = new StringBuilder();
        sb.append("////////// " + f.getName() + " @ " + f.getEntryPoint() + " (size=" + f.getBody().getNumAddresses() + ") //////////\n");
        DecompileResults r = di.decompileFunction(f, 120, monitor);
        if (r != null && r.decompileCompleted()) sb.append(r.getDecompiledFunction().getC());
        else sb.append("!! decompile failed\n");
        try (PrintWriter pw = new PrintWriter(new FileWriter(outdir + "/dec3_" + tag + ".c"))) { pw.print(sb); }
        println("dec3 " + tag + " ok");
    }

    void dumpVtable(Address a, int n, String label) {
        StringBuilder sb = new StringBuilder("=== VTABLE " + label + " @ " + a + " ===\n");
        for (int i = 0; i < n; i++) {
            Address slot = a.add(8L * i);
            long v;
            try { v = mem.getLong(slot); } catch (Exception e) { break; }
            Function f = fm.getFunctionAt(toAddr(v));
            sb.append("  [" + i + "] " + slot + " -> " + (f != null ? f.getName() + " @ " + f.getEntryPoint() : toAddr(v) + " (data)") + "\n");
        }
        println(sb.toString());
    }

    void xrefsTo(String label, Address t) {
        StringBuilder sb = new StringBuilder("=== XREFS " + label + " " + t + " ===\n");
        ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(t);
        boolean any = false;
        while (ri.hasNext()) {
            Reference r = ri.next();
            Address from = r.getFromAddress();
            Function cf = fm.getFunctionContaining(from);
            sb.append("  [" + r.getReferenceType() + "] " + from + " in " + (cf != null ? cf.getName() + " @ " + cf.getEntryPoint() : "(no func)") + "\n");
            any = true;
        }
        if (!any) sb.append("  (none)\n");
        println(sb.toString());
    }

    public void run() throws Exception {
        String[] args = getScriptArgs();
        outdir = args[0];
        mem = currentProgram.getMemory(); fm = currentProgram.getFunctionManager(); st = currentProgram.getSymbolTable();
        di = new DecompInterface(); di.openProgram(currentProgram);

        decompTo(toAddr("18001b9c0"), "OnClientConnected");
        decompTo(toAddr("18001ba40"), "OnClientDisconnected");
        decompTo(toAddr("18002df44"), "PH_SendNextMessage");
        decompTo(toAddr("18002b744"), "PH_Disconnect");

        // full vtables
        dumpVtable(toAddr("18003a628"), 30, "VirtualDevice_full");
        dumpVtable(toAddr("18003a6e0"), 8, "IVirtualDeviceMemoryInfo");
        dumpVtable(toAddr("18003a848"), 8, "IQueryableResourceDevice");
        dumpVtable(toAddr("18003a4c8"), 6, "VmSharableObject_vt");
        dumpVtable(toAddr("18003a0d8"), 8, "VmModuleBase_area");
        dumpVtable(toAddr("18003ac80"), 10, "IVMBusTransportClient_full");

        // xrefs evidence
        String[][] xs = {
            {"18002ac78", "TryProcess_VersionRequest"}, {"18002a674", "TryProcess_CapabilitiesReport"},
            {"18002aa10", "TryProcess_StatusReport"}, {"18002a540", "TryProcess_BalloonResponse"},
            {"18002ab44", "TryProcess_UnballoonResponse"}, {"18002a7a8", "TryProcess_HotAddResponse"},
            {"18002a8dc", "TryProcess_RemoveResponse"},
            {"18002bec8", "EvtReceivedVersionRequest"}, {"18002b980", "EvtReceivedCapabilitiesReport"},
            {"18002be04", "EvtReceivedStatusReport"}, {"18002b7b4", "EvtReceivedBalloonResponse"},
            {"18002be90", "EvtReceivedUnballoonResponse"}, {"18002ba58", "EvtReceivedHotAddResponse"},
            {"18002bc38", "EvtReceivedRemoveResponse"},
            {"18002ca9c", "ProtocolVerifyMessage"}, {"18002b744", "Disconnect"},
            {"180031c10", "OnCompletion"}, {"180032634", "ProcessCompletionList"},
            {"18001b9c0", "OnClientConnected"}, {"18001ba40", "OnClientDisconnected"},
            {"180024100", "SendNextMessage"}, {"18002df44", "PH_SendNextMessage"},
            {"180019290", "IncreaseMemory"}, {"180015d20", "DecreaseMemory"},
            {"18001beb0", "OnServiceReset"}, {"18001bd60", "OnMemoryParametersUpdated"},
            {"18001d3b0", "Pause"}, {"180023810", "Resume"}, {"18001f380", "PowerOnCold"},
            {"18001fb70", "PowerOnRestore"}, {"18001f2a0", "PowerOff"}, {"180023b00", "Save"},
            {"180025a40", "Teardown"}, {"180019a90", "Initialize"}, {"1800240b0", "SaveReservedResources"},
            {"180016ee0", "FastDispatchWorkCallback"}, {"18001ea30", "PipeConnectionTimerCallback"},
            {"18001e978", "PipeConnectionTimedOut"}, {"180031c10", "OnCompletion2"}
        };
        LinkedHashSet<String> done = new LinkedHashSet<>();
        for (String[] x : xs) {
            if (done.contains(x[1])) continue;
            done.add(x[1]);
            xrefsTo(x[1], toAddr(x[0]));
        }

        di.dispose();
        println("[DONE] FinalRun");
    }
}
