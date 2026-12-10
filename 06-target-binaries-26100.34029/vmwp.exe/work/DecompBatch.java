import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;

public class DecompBatch extends GhidraScript {
    String[][] targets = {
        {"14002c800", "VndCompletionThread_RunSelf"},
        {"14002c9b0", "VndCompletionHandler_HandleVndCallback"},
        {"14000bbb0", "VndIce_HandlePendedIoPortExecution"},
        {"14000c470", "VndIce_HandleExecutionRequest"},
        {"1400145d4", "DispatchIoPortOperation"},
        {"14000bd00", "TryIoEmulation"},
        {"14000da3c", "ActuallyAttemptEmulation"},
        {"14000d304", "SetupForEmulation"},
        {"140015a78", "VidNotificationDispatcher_RegisterMmioHandler"},
        {"140017580", "VidNotificationDispatcher_RegisterMemoryBlockNotificationHandler"},
        {"14017e8c", "VidNotificationDispatcher_CreateHandlerContext"},
        {"14020dd60", "VidNotificationDispatcher_CreateMessageQueueInternal"},
        {"14020ec1c", "VidNotificationDispatcher_RegisterIoPortHandler"},
        {"14020e158", "VidNotificationDispatcher_FindMmioHandler"},
        {"140210c3c", "MmioWriteCheckDoorbell"},
        {"14020f0b4", "VidNotificationDispatcher_RegisterMmioDoorbell"},
        {"140210d3c", "RegisterDoorbell"},
        {"14022b980", "VmbComMsrHandlerAdapter_ReadCallback"},
        {"14022bff0", "VmbComMsrHandlerAdapter_WriteCallback"},
        {"14022b6d0", "VmbComApicEoiHandlerAdapter_ApicEoiCallback"},
        {"14022b8c0", "VmbComExceptionHandlerAdapter_NotifyCallback"},
        {"1400b2c50", "GuestCrashManager_ReadMsrCallback"},
        {"1400b3d90", "GuestCrashManager_WriteMsrCallback"},
        {"1400b2d20", "GuestCrashManager_WriteCrashRegister"},
        {"1400b46b8", "GuestCrashDumpWriter_InitiateDump"},
        {"14007e9d0", "ComVirtualMachine_SynthFcPnpEvent"},
        {"1400ae4e8", "VirtualMachine_SynthFcPnpEvent"},
        {"140048b30", "VidPartitionManager_RegisterMemoryBlockNotificationHandler"},
        {"14003cbb0", "VND_HANDLER_CONTEXT_NotifyIoPortRead"},
        {"140033b20", "VND_HANDLER_CONTEXT_NotifyIoPortWrite"},
        {"140040410", "VND_HANDLER_CONTEXT_NotifyMmioRead"},
        {"14002d530", "VND_HANDLER_CONTEXT_NotifyMmioWrite"},
        {"140039fd0", "VmbCallback_NotifyIoPortRead"},
        {"14002ffa0", "VmbCallback_NotifyIoPortWrite"},
        {"14003d2e0", "VmbCallback_NotifyMmioRead"},
        {"140030000", "VmbCallback_NotifyMmioWrite"},
        {"14002f340", "HDV_IPC_DeviceHostServices_InitializeIpcCall"},
        {"140236b10", "HDV_IPC_DeviceHostServices_Initialize"},
        {"14020eec4", "VidNotificationDispatcher_RegisterMbHandler"}
    };

    public void run() throws Exception {
        String dir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmwp.exe/work/decomp";
        new File(dir).mkdirs();
        FunctionManager fm = currentProgram.getFunctionManager();
        DecompInterface di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        di.openProgram(currentProgram);
        for (String[] t : targets) {
            Address a = toAddr(t[0]);
            Function f = fm.getFunctionContaining(a);
            if (f == null) { println("[MISS] " + t[0]); continue; }
            DecompileResults r = di.decompileFunction(f, 120, monitor);
            String code = (r != null && r.decompileCompleted()) ? r.getDecompiledFunction().getC() : "!!decompile failed";
            PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(dir + "/" + t[1] + ".c")));
            pw.println("////////// " + f.getName() + "  full-scope: " + scopeName(f) + " @ " + f.getEntryPoint() + " //////////");
            pw.print(code);
            pw.close();
            println("[OK] " + t[1] + " (" + code.length() + " chars)");
        }
        di.dispose();
        println("[DecompBatch] done");
    }

    String scopeName(Function f) {
        Namespace p = f.getParentNamespace();
        return (p != null && p.getID() != Namespace.GLOBAL_NAMESPACE_ID) ? p.getName(true) : "(global)";
    }
}
