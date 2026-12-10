import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class FindRegistrations2 extends GhidraScript {
    // address -> label of internal registration / dispatch functions
    String[][] targets = {
        {"14020ec1c", "VmbComEmulationServices::RegisterIoPortHandler(imp)"},
        {"14003e790", "RegisterIoPortHandler(a)"},
        {"14003e898", "RegisterIoPortHandler(b)"},
        {"140046db8", "RegisterIoPortHandlerForEmulator"},
        {"140015a78", "RegisterMmioHandler(VidCreateMmioGpaRange)"},
        {"14020f0b4", "RegisterMmioDoorbell"},
        {"140210d3c", "RegisterDoorbell(VidCreateSynicPort)"},
        {"140017580", "RegisterMemoryBlockNotificationHandler"},
        {"140185710", "RegisterForEmulationOnMemoryWrite(a)"},
        {"140199334", "RegisterForEmulationOnMemoryWrite(b)"},
        {"14022aba0", "RegisterForEmulationOnMemoryWrite(c)"},
        {"14002c800", "RunSelf(VidMessageSlotHandleAndGetNext pump)"},
        {"140211a64", "SetInactive(pump2)"},
        {"14017cb40", "ControlAccessTracking"},
        {"14020f3d4", "RegisterMsrHandler"},
        {"14020e870", "RegisterExceptionHandler"},
        {"14020e4d0", "RegisterApicEoiHandler"},
        {"14020f5a4", "RegisterTripleFaultHandler"},
        {"14020e6a0", "RegisterCpuidNotificationHandler"},
        {"14020ea4c", "RegisterHypervisorRestartHandler"},
        {"140045690", "WSAEventSelect-user1"},
        {"140207c30", "PrepareForKeys(VidSetMailboxKey)"}
    };

    public void run() throws Exception {
        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmwp.exe/work/registrations2.txt";
        FunctionManager fm = currentProgram.getFunctionManager();
        DecompInterface di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        di.openProgram(currentProgram);
        PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(out)));
        Map<Function, String> decompCache = new HashMap<>();

        for (String[] tgt : targets) {
            pw.println("\n########## TARGET: " + tgt[1] + " @ " + tgt[0] + " ##########");
            Address fa = toAddr(tgt[0]);
            // the wrapper function may start before this address; find containing
            Function target = fm.getFunctionContaining(fa);
            if (target == null) { pw.println("[MISSING] no function containing " + tgt[0]); continue; }
            pw.println("[target function] " + target.getName() + " @ " + target.getEntryPoint());
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(target.getEntryPoint());
            List<Reference> refs = new ArrayList<>();
            while (ri.hasNext()) refs.add(ri.next());
            pw.println("[xref count] " + refs.size());
            for (Reference r : refs) {
                Address from = r.getFromAddress();
                Function caller = fm.getFunctionContaining(from);
                if (caller == null) { pw.println("[xref] " + from + " <- <no function>"); continue; }
                pw.println("[xref] caller=" + caller.getName() + " @ " + caller.getEntryPoint() + " site=" + from);
                String c;
                if (decompCache.containsKey(caller)) c = decompCache.get(caller);
                else {
                    DecompileResults res = di.decompileFunction(caller, 60, monitor);
                    c = (res != null && res.decompileCompleted()) ? res.getDecompiledFunction().getC() : "!!decompile failed";
                    decompCache.put(caller, c);
                }
                String[] lines = c.split("\n");
                String addrHex = from.toString();
                int hit = -1;
                for (int i = 0; i < lines.length; i++) if (lines[i].contains(addrHex)) { hit = i; break; }
                if (hit < 0) for (int i = 0; i < lines.length; i++) if (lines[i].contains(target.getName())) { hit = i; break; }
                if (hit >= 0) {
                    int lo = Math.max(0, hit - 4), hi = Math.min(lines.length - 1, hit + 4);
                    for (int i = lo; i <= hi; i++) pw.println("    | " + lines[i]);
                } else {
                    pw.println("    | (call site line not located)");
                }
            }
        }
        di.dispose();
        pw.close();
        println("[FindRegistrations2] wrote " + out);
    }
}
