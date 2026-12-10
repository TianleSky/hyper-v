import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;

public class DecompVmsIf extends GhidraScript {
    public void run() throws Exception {
        String[] targets = {
            "180002560", // VmsIfMemFree
            "1800025a0", // VmsIfCapsFindCapability
            "180002620", // VmsIfCapsGetCapability
            "180002680", // VmsIfCapsInitializeLibrary
            "180002860", // VmsIfCapsIsFeaturePresent
            "1800028a0", // VmsIfCapsIsFixPresent
            "1800028e0", // VmsIfCapsQueryCapabilities
            "180009d40", // VmsIfDriverClose
            "180009df0", // VmsIfDriverOpen
            "180009e30", // VmsIfDriverOpenWithFileName
            "18000a640", // VmsIfIoEnumeratorExecuteEx
            "18000a920", // VmsIfIoEnumeratorPrepareEx
            "18000a440", // VmsIfIoExecuteEx
            "18000a590", // VmsIfIoFinalize
            "18000a5d0", // VmsIfIoPrepareEx
            "18000a3c0", // VmsIfCoreDeinitialize
            "18000a400", // VmsIfCoreInitialize
            "180009f80", // VmsIfRegisterHandle
            "180008db8", // VmsIfDriverOpenRaw
            "180008f80", // VmsIfpCoreNotifyCapabilityChangeFn
            "180008f8c", // VmsIfpCoreQueryVmswitchCapabilities
            "180009038", // VmsIfpInitialQueryVmswitchCapabilities
            "180009140", // VmsIfpIsValidHandle
            "18000a210", // VmsIfpCoreLogFn
            "18000a224", // VmsIfpIoPrepareEx2
            "180001ca4", // DllMain
            "1800024c0", // VmsIfIoctlMemAlloc
            "1800024f4", // VmsIfpMemAlloc
            "18000abbc", // NvLibCapsFillFromInferenceDb
            "18000ac54", // NvLibCapsFindCapability
            "18000acb8", // NvLibCapsGetEffectiveCapability
            "18000ae04", // NvLibCapsGetMaxIdFromInferenceDb
            "18000ae78", // NvLibCapsIsFeatureDeprecated
            "18000af04", // NvLibCapsIsFeaturePresent
            "18000afb0", // NvLibCapsIsFixDeprecated
            "18000b03c", // NvLibCapsIsFixPresent
            "18000b0e8", // NvLibCapsIsPresentInInferenceDb
            "18000b15c", // NvLibGetInferredSize
            "18000b220", // LibIoctlAddArrayRecordEx
            "18000b2c0", // LibIoctlAddRecordEx
            "18000b404", // LibIoctlDeinitializeOperation
            "18000b4c0", // LibIoctlDeviceIoControl
            "18000b670", // LibIoctlGetRecordEx
            "18000b850", // LibIoctlPrivAllocateLegacyInputBuffer
            "18000ba8c", // LibIoctlPrivConstructInputBuffer
            "18000bb74", // LibIoctlPrivInitializeLegacyInfo
            "18000bcc8", // LibIoctlPrivInitializeOperation
            "18000be58", // LibIoctlPrivReAllocateInputBuffer
            "18000bf58", // LibIoctlPrivSendIoctl
            "18000c394", // LibIoctlPrivSetInitialOutputBuffer
            "18000c480", // LibIoctlReInitializeOperation
            "18000c5f8", // LibIoctlGetArrayRecordElementEx
            "18000c838", // LibIoctlGetArrayRecordInfoEx
            "18000c8e8", // LibIoctlHelperAddArrayRecord
            "18000ca00", // LibIoctlHelperAddArrayRecordElement
            "18000cb98", // LibIoctlHelperCalculateSizeInLegacyBuffer
            "18000d080", // LibIoctlHelperCopyRecordToLegacyBuffer
            "18000d58c", // LibIoctlHelperCopyRecordToVersionedBuffer
            "18000d6d4", // LibIoctlHelperDeinitializeOperation
            "18000d778", // LibIoctlHelperInitializeOperation
            "18000d8a8", // LibIoctlHelperPrivConvertError
            "18000d8fc", // LibIoctlHelperPrivGetRecordInfoFromLegacyBuffer
            "18000dc28", // LibIoctlHelperPrivGetVersionedArrayRecordInfo
            "18000ddf0", // LibIoctlHelperPrivValidateLegacyBufferInfo
            "18000de7c", // LibIoctlValidateLegacyInfo
            "18000e0b0"  // VmsIoctlGetLegacyInfo
        };
        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        opts.setMaxInstructions(20000);
        di.setOptions(opts);
        di.openProgram(currentProgram);
        StringBuilder sb = new StringBuilder();
        for (String t : targets) {
            Address a = toAddr(t);
            Function f = currentProgram.getFunctionManager().getFunctionAt(a);
            if (f == null) { sb.append("!! no func @ " + t + "\n"); continue; }
            sb.append("\n////////// " + f.getName() + " @ " + a + " //////////\n");
            DecompileResults r = di.decompileFunction(f, 90, monitor);
            if (r != null && r.decompileCompleted())
                sb.append(r.getDecompiledFunction().getC());
            else
                sb.append("!! decompile failed: " + (r != null ? r.getErrorMessage() : "null") + "\n");
        }
        di.dispose();
        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmsifcore.dll/work/decomp.txt";
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(out), "UTF-8"))) { pw.print(sb); }
        println("[DecompVmsIf] WROTE: " + out);
    }
}
