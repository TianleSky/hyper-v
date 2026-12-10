import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class CombinedDump extends GhidraScript {
    Memory mem;
    FunctionManager fm;
    SymbolTable st;
    DecompInterface di;
    String outdir;

    String guidAt(Address a) {
        try {
            byte[] b = new byte[16];
            mem.getBytes(a, b);
            int d1 = (b[0]&0xff) | ((b[1]&0xff)<<8) | ((b[2]&0xff)<<16) | ((b[3]&0xff)<<24);
            int d2 = (b[4]&0xff) | ((b[5]&0xff)<<8);
            int d3 = (b[6]&0xff) | ((b[7]&0xff)<<8);
            StringBuilder sb = new StringBuilder(String.format("{%08X-%04X-%04X-", d1, d2, d3));
            for (int i = 8; i < 10; i++) sb.append(String.format("%02X", b[i]));
            sb.append('-');
            for (int i = 10; i < 16; i++) sb.append(String.format("%02X", b[i]));
            sb.append('}');
            return sb.toString();
        } catch (Exception e) { return "?"; }
    }

    void dumpVtable(Address a, int maxSlots, String label) throws Exception {
        StringBuilder sb = new StringBuilder();
        sb.append("=== VTABLE " + label + " @ " + a + " ===\n");
        for (int i = 0; i < maxSlots; i++) {
            Address slot = a.add(8L * i);
            long v;
            try { v = mem.getLong(slot); } catch (Exception e) { break; }
            Function f = fm.getFunctionAt(toAddr(v));
            if (f == null) { sb.append("  [" + i + "] " + slot + " -> " + toAddr(v) + " (not a function)\n"); continue; }
            sb.append("  [" + i + "] " + slot + " -> " + f.getName() + " @ " + f.getEntryPoint() + "\n");
        }
        println(sb.toString());
    }

    void decompTo(Address a, String tag) throws Exception {
        Function f = fm.getFunctionAt(a);
        if (f == null) f = getFunctionContaining(a);
        if (f == null) { println("!! no func at " + a + " for " + tag); return; }
        StringBuilder sb = new StringBuilder();
        sb.append("////////// " + f.getName() + " @ " + f.getEntryPoint() + " (size=" + f.getBody().getNumAddresses() + ") //////////\n");
        DecompileResults r = di.decompileFunction(f, 120, monitor);
        if (r != null && r.decompileCompleted()) sb.append(r.getDecompiledFunction().getC());
        else sb.append("!! decompile failed\n");
        try (PrintWriter pw = new PrintWriter(new FileWriter(outdir + "/dec2_" + tag + ".c"))) { pw.print(sb); }
        println("dec2 " + tag + " ok");
    }

    public void run() throws Exception {
        String[] args = getScriptArgs();
        outdir = args[0];
        mem = currentProgram.getMemory();
        fm = currentProgram.getFunctionManager();
        st = currentProgram.getSymbolTable();
        di = new DecompInterface();
        di.openProgram(currentProgram);

        // 1. vtables
        dumpVtable(toAddr("18003a990"), 8, "DynMemDevice_IVMBusPipeIOCallbacks");
        dumpVtable(toAddr("18003ac80"), 12, "VMBusPipeIO_IVMBusTransportClient");
        dumpVtable(toAddr("18003a8c0"), 18, "IDynMemDevice_area");
        dumpVtable(toAddr("18003a488"), 11, "IMemoryOperations");
        dumpVtable(toAddr("18003a628"), 18, "VirtualDevice_vt");
        dumpVtable(toAddr("18003a870"), 6, "VmDispatcher_vt");
        dumpVtable(toAddr("18003aa38"), 6, "ClassFactory_IClassFactory");
        dumpVtable(toAddr("18003a5b8"), 7, "IModifiableResourceDevice");

        // 2. GUIDs
        String[] guids = {"180040358:DYNMEM_DEVICE_ID", "180040360:DAT_after_DYNMEM_DEVICE_ID",
                          "180040120:GUID_20beef08", "180040130:GUID_a5008a47", "18003ffa0:GUID_758f8814",
                          "18003fb48:GUID_35edffbf", "18003fbc8:GUID_0693ed7d", "18003d5a0:GUID_7f2d6c5b",
                          "18003fe10:GUID_0c27cfdd", "18003fc38:GUID_2e223c59", "18003fcd8:GUID_7279fc81"};
        for (String g : guids) {
            String[] p = g.split(":");
            println("GUID " + p[1] + " @ " + p[0] + " = " + guidAt(toAddr(p[0])));
        }

        // 3. decompile fixed list
        String[][] fixed = {
            {"18001b900", "cb_OnClientConnected"}, {"18001b980", "cb_OnClientDisconnected"},
            {"18001ba70", "cb_OnError"}, {"18001be50", "cb_OnMessageSent"},
            {"180032634", "ProcessCompletionList"}, {"180030d30", "CompletionDispatcher"},
            {"180019a90", "Initialize"}, {"18001f490", "PowerOnHandler"},
            {"180023074", "Dev_Restore"}, {"18002d130", "PH_Restore"}, {"18002d770", "PH_Save"},
            {"18002bec8", "EvtReceivedVersionRequest"}, {"18002b7b4", "EvtReceivedBalloonResponse"},
            {"18002be04", "EvtReceivedStatusReport"},
            {"180016450", "DispatchTask"}, {"180016310", "Dispatch"},
            {"180023810", "Resume"}, {"18001d3b0", "Pause"},
            {"18000da90", "exp_DllGetClassObject"}, {"18000dac0", "exp_DllRegisterServer"},
            {"18000dad0", "exp_DllUnregisterServer"}, {"18000da60", "exp_DllCanUnloadNow"},
            {"180002a20", "entry_DllMain"}, {"180002a70", "tls_callback_0"}
        };
        for (String[] t : fixed) {
            try { decompTo(toAddr(t[0]), t[1]); } catch (Exception e) { println("!! " + t[1] + ": " + e); }
        }

        // 4. decompile vtable slot targets of the two transport-related vtables
        Address[] vt = {toAddr("18003a990"), toAddr("18003ac80")};
        String[] vtn = {"cb4", "tc"};
        for (int vi = 0; vi < vt.length; vi++) {
            for (int i = 0; i < 12; i++) {
                Address slot = vt[vi].add(8L * i);
                long v;
                try { v = mem.getLong(slot); } catch (Exception e) { break; }
                Function f = fm.getFunctionAt(toAddr(v));
                if (f == null) break;
                String nm = f.getName().replaceAll("[^A-Za-z0-9_]", "_");
                decompTo(f.getEntryPoint(), vtn[vi] + "_" + i + "_" + nm);
            }
        }

        di.dispose();
        println("[DONE] CombinedDump");
    }
}
