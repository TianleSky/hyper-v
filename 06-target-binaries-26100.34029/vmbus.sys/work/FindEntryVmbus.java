import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;
import java.io.*;

public class FindEntryVmbus extends GhidraScript {

    void dumpXrefs(String t, PrintWriter out) {
        SymbolTable st = currentProgram.getSymbolTable();
        List<Symbol> syms = new ArrayList<>();
        SymbolIterator si = st.getSymbols(t);
        while (si.hasNext()) syms.add(si.next());
        if (syms.isEmpty()) { out.println("[MISS] " + t); return; }
        for (Symbol s : syms) {
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
            int n = 0;
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function caller = currentProgram.getFunctionManager().getFunctionContaining(r.getFromAddress());
                String cn = caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?";
                out.println("[XREF] " + t + "  <-  " + cn + "  (at " + r.getFromAddress() + ")");
                n++;
            }
            if (n == 0) out.println("[XREF] " + t + "  <-  (no refs to " + s.getAddress() + ")");
        }
    }

    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmbus.sys/work/find_out.txt";
        PrintWriter out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        out.println("========== vmbus.sys entry analysis ==========");

        SymbolTable st = currentProgram.getSymbolTable();
        AddressIterator epi = st.getExternalEntryPointIterator();
        while (epi.hasNext()) {
            Address a = epi.next();
            Function f = currentProgram.getFunctionManager().getFunctionAt(a);
            out.println("[EntryPoint] " + a + "  " + (f != null ? f.getName() : "?"));
        }
        SymbolIterator ds = st.getSymbols("DriverEntry");
        while (ds.hasNext()) out.println("[DriverEntry] " + ds.next().getAddress());

        FunctionIterator fi = currentProgram.getFunctionManager().getFunctions(true);
        int total = 0, named = 0;
        while (fi.hasNext()) {
            Function f = fi.next(); total++;
            String nm = f.getName();
            if (!nm.startsWith("FUN_") && !nm.startsWith("thunk_")) named++;
        }
        out.println("[STAT] total functions: " + total + ", named (PDB?): " + named);

        String[] targets = {
            "WdfDriverCreate", "WdfDeviceInitSetPnpPowerEventCallbacks",
            "WdfDeviceInitSetFileObjectConfig", "WdfDeviceInitSetIoInCallerContextCallback",
            "WdfIoQueueCreate", "WdfInterruptCreate", "WdfControlDeviceInitAllocate",
            "WdfDeviceCreate", "WdfDeviceInitAssignSDDLString", "WdfDeviceInitSetExclusive",
            "WdfDeviceInitSetRequestAttributes", "WdfDeviceInitSetPowerPolicyEventCallbacks",
            "WdfDeviceInitSetPowerPolicyOwnership", "WdfFdoInitSetFilter",
            "WdfDeviceInitSetDeviceInterfaceState", "WdfDeviceSetSpecialFileSupport",
            "HvlRegisterInterruptCallback", "HvlUnregisterInterruptCallback",
            "HvlSchedulerAssistAcknowledgeEvents", "HvlIsSchedulerAssistAvailable",
            "HvlPerformEndOfInterrupt", "HvlInvokeHypercall",
            "WinHvGetSintMessage2", "WinHvGetSintEventFlags", "WinHvGetSintEventFlags2",
            "WinHvSetSint2", "WinHvSetEndOfMessage2", "WinHvPostMessage2",
            "WinHvSignalEvent", "WinHvReconnectSynic", "WinHvAllocateOverlayPages",
            "WinHvFreeOverlayPages", "WinHvModifySparseGpaPageHostVisibility",
            "WinHvNtProcessorToVpIndex",
            "HvSocketProviderStart", "HvSocketProviderStop", "HvSocketFillInterface",
            "IoWMIRegistrationControl", "IoConnectInterrupt", "IoDisconnectInterrupt",
            "IoQueueWorkItem", "IoAllocateWorkItem", "IoFreeWorkItem",
            "KeInitializeDpc", "KeInsertQueueDpc", "KeSetTargetProcessorDpcEx",
            "KeInitializeTimer", "KeSetTimer", "KeCancelTimer",
            "ExRegisterCallback", "ExCreateCallback",
            "PsCreateSystemThread", "PsCreateSystemThreadEx",
            "IoGetDeviceObjectPointer", "MmMapMemoryDumpMdlEx",
            "DbgkWerCaptureLiveKernelDump", "PoSetHiberRange",
            "KeInitializeQueue", "KeInsertQueue", "KeRemoveQueue", "KeRundownQueue",
            "VmbChannelAllocate", "VmbChannelInitSetProcessPacketCallbacks",
            "VmbChannelInitSetProcessPacketCallbacksEx", "VmbChannelInitSetStateChangeCallbacks",
            "VmbChannelEnable", "VmbChannelStart", "VmbChannelInitialize",
            "VmbChannelInitSetFriendlyName", "VmbChannelCleanup",
            "VmbChannelGetVMBusInterface", "VmbChannelCreateGpadlFromMdl",
            "VmbChannelCreateGpadlFromBuffer", "VmbChannelCreateGpadlFromPfnList",
            "VmbChannelGetInterfaceInstance", "VmbChannelGetOfferData"
        };
        out.println("--- import xrefs ---");
        for (String t : targets) dumpXrefs(t, out);

        out.println("--- ALL external functions and their callers ---");
        FunctionIterator ext = currentProgram.getFunctionManager().getExternalFunctions();
        while (ext.hasNext()) {
            Function f = ext.next();
            String nm = f.getName();
            Address ea = f.getEntryPoint();
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(ea);
            int n = 0;
            StringBuilder callers = new StringBuilder();
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function caller = currentProgram.getFunctionManager().getFunctionContaining(r.getFromAddress());
                String cn = caller != null ? caller.getName() + "@" + caller.getEntryPoint() : String.valueOf(r.getFromAddress());
                if (callers.length() > 0) callers.append("; ");
                callers.append(cn);
                n++;
            }
            out.println("[EXT] " + nm + "  callers(" + n + "): " + callers);
        }
        out.close();
        println("done, wrote " + outPath);
    }
}
