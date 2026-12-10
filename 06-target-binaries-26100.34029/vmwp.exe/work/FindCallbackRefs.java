import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class FindCallbackRefs extends GhidraScript {
    String[][] targets = {
        {"14022b980", "VmbComMsrHandlerAdapter::ReadCallback"},
        {"14022bff0", "VmbComMsrHandlerAdapter::WriteCallback"},
        {"14022b8c0", "VmbComExceptionHandlerAdapter::NotifyCallback"},
        {"14022b6d0", "VmbComApicEoiHandlerAdapter::ApicEoiCallback"},
        {"1400b2c50", "GuestCrashManager::ReadMsrCallback"},
        {"1400b3d90", "GuestCrashManager::WriteMsrCallback"},
        {"14003cbb0", "VND_HANDLER_CONTEXT::NotifyIoPortRead"},
        {"140033b20", "VND_HANDLER_CONTEXT::NotifyIoPortWrite"},
        {"140040410", "VND_HANDLER_CONTEXT::NotifyMmioRead"},
        {"14002d530", "VND_HANDLER_CONTEXT::NotifyMmioWrite"},
        {"140039fd0", "VmbCallback::NotifyIoPortRead"},
        {"14002ffa0", "VmbCallback::NotifyIoPortWrite"},
        {"14003d2e0", "VmbCallback::NotifyMmioRead"},
        {"140030000", "VmbCallback::NotifyMmioWrite"},
        {"14002b95c", "VmbComMmioHandlerAdapter ctor"},
        {"14005b7f8", "VmbComIoPortHandlerAdapter ctor"},
        {"1401792ac", "make_unique<EmulationOnMemoryWriteHandler>"},
        {"14003e790", "RegisterIoPortHandler(a)"},
        {"14020c140", "VidPartitionManager::RegisterIoPortHandler"},
        {"14020c170", "VidPartitionManager::RegisterMmioHandler"},
        {"14020c180", "VidPartitionManager::RegisterMsrHandler"},
        {"14020c120", "VidPartitionManager::RegisterExceptionHandler"},
        {"14020c0a0", "VidPartitionManager::RegisterApicEoiHandler"},
        {"14020c0b0", "VidPartitionManager::RegisterCpuidNotificationHandler"},
        {"14020c190", "VidPartitionManager::RegisterTripleFaultHandler"},
        {"14020c130", "VidPartitionManager::RegisterHypervisorRestartHandler"},
        {"140048b30", "VidPartitionManager::RegisterMemoryBlockNotificationHandler"},
        {"14020c160", "VidPartitionManager::RegisterMmioDoorbell"}
    };

    public void run() throws Exception {
        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmwp.exe/work/callback_refs.txt";
        FunctionManager fm = currentProgram.getFunctionManager();
        PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(out)));

        for (String[] t : targets) {
            pw.println("\n##### " + t[1] + " @ " + t[0] + " #####");
            Address fa = toAddr(t[0]);
            Function f = fm.getFunctionAt(fa);
            if (f == null) f = fm.getFunctionContaining(fa);
            if (f == null) { pw.println("  [no function]"); continue; }
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(f.getEntryPoint());
            int n = 0;
            while (ri.hasNext()) {
                Reference r = ri.next();
                Address from = r.getFromAddress();
                String kind = r.getReferenceType().toString();
                Function c = fm.getFunctionContaining(from);
                Data d = currentProgram.getListing().getDataContaining(from);
                String loc;
                if (c != null) loc = "code:" + c.getName() + " @ " + c.getEntryPoint();
                else if (d != null) loc = "data:" + d.getLabel() + " @ " + d.getAddress() + " (" + d.getDataType().getName() + ")";
                else loc = "uncategorized";
                pw.println("  " + kind + " from " + from + "  <- " + loc);
                n++;
            }
            if (n == 0) pw.println("  [no refs found]");
        }
        pw.close();
        println("[FindCallbackRefs] wrote " + out);
    }
}
