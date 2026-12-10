import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;

public class XrefCallbackStores extends GhidraScript {
    public void run() throws Exception {
        String[] callbacks = {
            "NVhdParserDriverUnload",
            "NVhdIoParserEndIo",
            "NVhdIoReplayWorkItemRoutine",
            "NVhdParserMetaOpIoCompletion",
            "NVhdParserDiskRecoveryCompletionRoutine",
            "NVhdParserSetOptimizationsCompletionRoutine",
            "NVhdParserQoSStatusRequestCompletion",
            "_tlgEnableCallback",
            "WppClassicProviderCallback",
            "WppTraceCallback",
            "wil_details_OnFeatureUsageProviderFlushNotification",
            "VstorSendMediaNotification",
            "VstorSendNotification",
            "VstorCompleteScsiRequest"
        };
        String[] containers = {
            "DriverEntry",
            "NVhdIoInvokeMetaOpIoctl",
            "NVhdParserRecoverDisk",
            "NVhdParserSetDeviceOptimizations",
            "NVhdParserGetQoSStatusDisk",
            "NVhdIoFinalizeVhdmpRequest",
            "NVhdIoParserEndIo",
            "NVhdParserAttach",
            "TraceLoggingRegisterEx_EtwRegister_EtwSetInformation",
            "WppLoadTracingSupport",
            "WppInitKm",
            "wil_InitializeFeatureStaging",
            "NVhdParserExecuteScsiRequestDisk",
            "NVhdParserIssueScsiRequest",
            "NVhdParserFastCloseDisk",
            "NVhdParserMetaOpDispatch",
            "NVhdParserStartMetaOperation"
        };
        FunctionManager fm = currentProgram.getFunctionManager();
        PrintWriter out = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream("D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vhdparser.sys/work/callback_stores.txt"), "UTF-8"));
        for (String cname : containers) {
            boolean any = false;
            for (Function f : fm.getFunctions(true)) {
                if (!f.getName().equals(cname)) continue;
                InstructionIterator it = currentProgram.getListing().getInstructions(f.getBody(), true);
                while (it.hasNext()) {
                    Instruction ins = it.next();
                    Reference[] refs = ins.getReferencesFrom();
                    for (Reference r : refs) {
                        Symbol s = getSymbolAt(r.getToAddress());
                        if (s == null) continue;
                        String nm = s.getName();
                        for (String cb : callbacks) {
                            if (nm.equals(cb) || nm.equals("imp_" + cb) || nm.endsWith(cb)) {
                                out.println(cname + "  " + ins.getAddress() + "  " + ins.toString().replaceAll("\\s+", " ") + "  -> " + nm);
                                any = true;
                            }
                        }
                    }
                }
            }
            if (!any) out.println(cname + "  (no matching callback refs)");
        }
        out.close();
        println("[XrefCallbackStores] done");
    }
}
