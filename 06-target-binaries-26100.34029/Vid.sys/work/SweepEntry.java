import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class SweepEntry extends GhidraScript {
    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/Vid.sys/work/sweep1.txt";
        String decompPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/Vid.sys/work/driverentry.txt";
        StringBuilder sb = new StringBuilder();
        Program p = currentProgram;
        FunctionManager fm = p.getFunctionManager();
        SymbolTable st = p.getSymbolTable();

        sb.append("=== PROGRAM ===\n");
        sb.append("Name: ").append(p.getName()).append("\n");
        sb.append("ImageBase: ").append(p.getImageBase()).append("\n");
        sb.append("ExecutableFormat: ").append(p.getExecutableFormat()).append("\n");

        int nFuncs = 0;
        List<String> allFuncs = new ArrayList<>();
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            nFuncs++;
            allFuncs.add(f.getEntryPoint() + "  " + f.getName());
        }
        sb.append("Function count: ").append(nFuncs).append("\n");

        sb.append("\n=== EXTERNAL ENTRY POINTS / EXPORTS ===\n");
        for (Address a : st.getExternalEntryPointIterator()) {
            Function f = fm.getFunctionAt(a);
            sb.append(a).append("  ").append(f != null ? f.getName() : "?").append("\n");
        }

        sb.append("\n=== SYMBOL DriverEntry ===\n");
        for (Symbol s : st.getSymbols("DriverEntry")) sb.append("  ").append(s.getAddress()).append("\n");

        // key registration APIs whose callers register callbacks INTO this driver or expose surfaces
        String[] targets = {
            "ExRegisterCallback", "ExCreateCallback", "ExNotifyCallback", "ExUnregisterCallback",
            "ExRegisterExtension", "ExUnregisterExtension",
            "PsSetCreateProcessNotifyRoutine",
            "IoWMIRegistrationControl",
            "KeInitializeDpc",
            "PsCreateSystemThread",
            "ZwSetSystemInformation",
            "RtlRegisterFeatureConfigurationChangeNotification",
            "HvlRegisterWheaErrorNotification",
            "ExSubscribeWnfStateChange",
            "WinHvSetInterceptRoutine",
            "WinHvSetSchedulerNotificationRoutine",
            "WinHvSetLowMemoryPolicyRoutine",
            "WinHvSetDispatchNotificationEvent",
            "WinHvConfigureSchedulerAssistNotifications",
            "WinHvRegisterInterceptResult",
            "WinHvSetSystemInformation",
            "WinHvRunVpDispatchLoop",
            "WinHvStartVirtualProcessor",
            "WinHvGetSystemInformation",
            "WdfVersionBind",
            "WdfVersionBindClass",
            "IoInitializeTimer",
            "IoRegisterShutdownNotification",
            "KeInitializeThreadedDpc",
            "KeRegisterBugCheckCallback",
            "KeRegisterNmiCallback",
            "MmBadPointer"
        };
        sb.append("\n=== XREFS TO REGISTRATION APIS ===\n");
        for (String t : targets) {
            List<Symbol> syms = new ArrayList<>();
            st.getSymbols(t).forEachRemaining(syms::add);
            if (syms.isEmpty()) { sb.append("[MISS] ").append(t).append("\n"); continue; }
            for (Symbol s : syms) {
                ReferenceIterator ri = p.getReferenceManager().getReferencesTo(s.getAddress());
                boolean any = false;
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = fm.getFunctionContaining(r.getFromAddress());
                    sb.append("[XREF] ").append(t).append("  <-  ")
                      .append(caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?")
                      .append("  (at ").append(r.getFromAddress()).append(")\n");
                    any = true;
                }
                if (!any) sb.append("[NO-XREF] ").append(t).append("\n");
            }
        }

        sb.append("\n=== FUNCTIONS WITH INTERESTING NAME PATTERNS ===\n");
        String[] pats = {"ioctl","dispatch","callback","notify","intercept","restore","save","wmi","evt","dpc","worker","thread","queue","message","control","unload","startio","fastio","serialize","buffer","partition","vp","dmp","handler"};
        for (String s : allFuncs) {
            String ln = s.toLowerCase();
            for (String pat : pats) {
                if (ln.contains(pat)) { sb.append("  ").append(s).append("\n"); break; }
            }
        }

        sb.append("\n=== ALL FUNCTIONS ===\n");
        for (String s : allFuncs) sb.append("  ").append(s).append("\n");

        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"))) {
            pw.print(sb.toString());
        }
        println("WROTE: " + outPath + " (" + nFuncs + " functions)");

        // decompile DriverEntry
        DecompInterface di = new DecompInterface();
        di.openProgram(p);
        StringBuilder db = new StringBuilder();
        for (Symbol s : st.getSymbols("DriverEntry")) {
            Function f = fm.getFunctionAt(s.getAddress());
            if (f == null) continue;
            db.append("\n////////// DriverEntry @ ").append(f.getEntryPoint()).append(" //////////\n");
            DecompileResults r = di.decompileFunction(f, 120, monitor);
            if (r != null && r.decompileCompleted()) db.append(r.getDecompiledFunction().getC());
            else db.append("!! decompile failed\n");
        }
        di.dispose();
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(decompPath), "UTF-8"))) {
            pw.print(db.toString());
        }
        println("WROTE: " + decompPath);
    }
}
