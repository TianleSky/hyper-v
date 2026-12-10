import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;

public class DecompBatch2 extends GhidraScript {
    String[][] decomp = {
        {"14002b0b4", "VndCompletionHandler_Initialize"},
        {"14002b8dc", "CreateInstance_IVndMmioHandlerAdapter"},
        {"1402169dc", "VirtualMotherboard_CreateExceptionHandler"},
        {"14021b7d8", "VirtualMotherboard_RegisterMsrHandler"},
        {"14022be60", "VmbComEmulationServices_RegisterMsrHandler"},
        {"1400b28a8", "GuestCrashManager_Initialize"}
    };
    String[][] xrefTargets = {
        {"1400ae4e8", "VirtualMachine::SynthFcPnpEvent"},
        {"14007e9d0", "ComVirtualMachine::SynthFcPnpEvent"},
        {"1400b3d90", "GuestCrashManager::WriteMsrCallback"},
        {"14022bff0", "VmbComMsrHandlerAdapter::WriteCallback"},
        {"140017580", "VidNotificationDispatcher::RegisterMemoryBlockNotificationHandler"},
        {"14022aba0", "RegisterForEmulationOnMemoryWrite(c)"},
        {"14020e6a0", "VidNotificationDispatcher::RegisterCpuidNotificationHandler"},
        {"14020f5a4", "VidNotificationDispatcher::RegisterTripleFaultHandler"},
        {"14020ea4c", "VidNotificationDispatcher::RegisterHypervisorRestartHandler"}
    };

    public void run() throws Exception {
        String dir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmwp.exe/work/decomp";
        FunctionManager fm = currentProgram.getFunctionManager();
        DecompInterface di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        di.openProgram(currentProgram);
        for (String[] t : decomp) {
            Address a = toAddr(t[0]);
            Function f = fm.getFunctionContaining(a);
            if (f == null) { println("[MISS] " + t[0]); continue; }
            DecompileResults r = di.decompileFunction(f, 120, monitor);
            String code = (r != null && r.decompileCompleted()) ? r.getDecompiledFunction().getC() : "!!decompile failed";
            PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(dir + "/" + t[1] + ".c")));
            pw.println("////////// " + f.getName() + "  scope: " + scopeName(f) + " @ " + f.getEntryPoint() + " //////////");
            pw.print(code);
            pw.close();
            println("[OK] " + t[1]);
        }
        di.dispose();

        PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(dir + "/../xrefs2.txt")));
        for (String[] t : xrefTargets) {
            Address a = toAddr(t[0]);
            Function f = fm.getFunctionAt(a);
            if (f == null) { pw.println("[MISS] " + t[1]); continue; }
            pw.println("\n##### xrefs to " + t[1] + " @ " + f.getEntryPoint() + " #####");
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(f.getEntryPoint());
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function c = fm.getFunctionContaining(r.getFromAddress());
                Data d = currentProgram.getListing().getDataContaining(r.getFromAddress());
                String loc = (c != null) ? "code:" + c.getName() + " @ " + c.getEntryPoint()
                    : (d != null ? "data:" + d.getLabel() + " @ " + d.getAddress() : "uncategorized");
                pw.println("  " + r.getReferenceType() + " " + r.getFromAddress() + " <- " + loc);
            }
        }
        pw.close();
        println("[DecompBatch2] done");
    }

    String scopeName(Function f) {
        Namespace p = f.getParentNamespace();
        return (p != null && p.getID() != Namespace.GLOBAL_NAMESPACE_ID) ? p.getName(true) : "(global)";
    }
}
