import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class FindRegistrations extends GhidraScript {
    String[] targets = {
        "VidRegisterIoPortHandler",
        "VidRegisterMsrAddressHandler",
        "VidRegisterExceptionHandler",
        "VidRegisterApicEoiHandler",
        "VidRegisterTripleFaultHandler",
        "VidRegisterCpuidHandler",
        "VidRegisterHypervisorRestartHandler",
        "VidUnregisterHandler",
        "VidCreateMmioGpaRange",
        "VidCreateSynicPort",
        "VidHandleMessageAndGetNext",
        "VidMessageSlotHandleAndGetNext",
        "VidSetMemoryBlockNotificationQueue",
        "VidSetMemoryBlockClientNotifications",
        "VidCheckForIoIntercept",
        "NdrServerCall2",
        "NdrServerCallAll",
        "VidSetMailboxKey",
        "VidRegisterCpuidResult",
        "VidControlGpaAccessTracking"
    };

    public void run() throws Exception {
        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmwp.exe/work/registrations.txt";
        SymbolTable st = currentProgram.getSymbolTable();
        FunctionManager fm = currentProgram.getFunctionManager();
        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        di.setOptions(opts);
        di.openProgram(currentProgram);
        PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(out)));
        Map<Function, String> decompCache = new HashMap<>();

        for (String t : targets) {
            pw.println("\n########## TARGET: " + t + " ##########");
            SymbolIterator it = st.getSymbols(t);
            List<Symbol> syms = new ArrayList<>();
            it.forEachRemaining(syms::add);
            if (syms.isEmpty()) { pw.println("[MISSING] no symbol named " + t); continue; }
            for (Symbol s : syms) {
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
                boolean any = false;
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Address from = r.getFromAddress();
                    Function caller = fm.getFunctionContaining(from);
                    if (caller == null) { pw.println("[xref] " + from + " <- <no function>"); continue; }
                    any = true;
                    pw.println("[xref] caller=" + caller.getName() + " @ " + caller.getEntryPoint() + "  site=" + from);
                    String c;
                    if (decompCache.containsKey(caller)) c = decompCache.get(caller);
                    else {
                        DecompileResults res = di.decompileFunction(caller, 60, monitor);
                        c = (res != null && res.decompileCompleted()) ? res.getDecompiledFunction().getC() : "!!decompile failed";
                        decompCache.put(caller, c);
                    }
                    // print lines around the call site
                    String[] lines = c.split("\n");
                    String addrHex = from.toString();
                    int hit = -1;
                    for (int i = 0; i < lines.length; i++) {
                        if (lines[i].contains(addrHex)) { hit = i; break; }
                    }
                    if (hit < 0) {
                        for (int i = 0; i < lines.length; i++) {
                            if (lines[i].contains(t)) { hit = i; break; }
                        }
                    }
                    if (hit >= 0) {
                        int lo = Math.max(0, hit - 2), hi = Math.min(lines.length - 1, hit + 2);
                        for (int i = lo; i <= hi; i++) pw.println("    | " + lines[i]);
                    } else {
                        pw.println("    | (call site line not located, first 5 lines follow)");
                        for (int i = 0; i < Math.min(5, lines.length); i++) pw.println("    | " + lines[i]);
                    }
                }
                if (!any) pw.println("[NO XREFS] " + t + " @ " + s.getAddress());
            }
        }
        di.dispose();
        pw.close();
        println("[FindRegistrations] wrote " + out);
    }
}
