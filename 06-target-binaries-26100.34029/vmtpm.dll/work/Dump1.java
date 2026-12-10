import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class Dump1 extends GhidraScript {
    String OUT = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmtpm.dll/work/";

    String[] DECOMP = {
        // COM exports & class factory
        "0x18000b038 DllGetClassObject",
        "0x18000c520 DllCanUnloadNow",
        "0x18000b1a8 DllRegisterServer",
        "0x18000b344 DllUnregisterServer",
        "0x18000b144 DllMain",
        "0x180014c60 _RegisterClass",
        "0x180015170 _UnregisterClass",
        "0x180014370 CreateInstance_IClassFactory",
        "0x180014800 LockServer",
        "0x180014500 CreateUnknown",
        "0x180014888 OnFirstUserAdded_classobj",
        // VTpmDevice object
        "0x18000deb4 VTpmDevice_ctor",
        "0x18000ff94 Initialize_overload1",
        "0x180010160 Initialize_overload2",
        "0x180010628 Initialize_overload3",
        "0x18001090c Initialize_overload4",
        "0x180010964 InitializeDeviceStateCold",
        "0x180010b88 InitializeDeviceStateRestore",
        "0x18000ea10 CancelTpmCommand",
        "0x18000ec48 ConnectTrustlet",
        "0x18000d3bc TrustletExecuteCommand",
        "0x18000f604 ExecuteTpmCommandFromGuest",
        "0x180013690 s_ExecuteTpmCommand",
        "0x180012d68 StartIo",
        "0x180013810 MapSharedMemory",
        "0x180013f5c UnmapSharedMemory",
        "0x180013a60 NotifyIoPortRead",
        "0x180013ba0 NotifyIoPortWrite",
        "0x180013cc0 NotifyMmioRead",
        "0x180013db0 NotifyMmioWrite",
        "0x180011a60 PowerOn",
        "0x180011c20 PowerOnCold",
        "0x180011d10 PowerOnRestore",
        "0x180011960 PowerOff",
        "0x180011760 Pause",
        "0x18000f730 Resume",
        "0x1800124e0 Reset",
        "0x180011880 PostReset",
        "0x180012570 Save_overload1",
        "0x180012904 Save_overload2",
        "0x180012950 SaveCompatibilityInfo",
        "0x180012b30 SaveReservedResources",
        "0x180011800 PersistState",
        "0x180013078 Teardown_overload1",
        "0x1800130f0 Teardown_overload2",
        "0x18000f538 ExecutePendingPPI",
        "0x180011de4 ProcessPPIOperations",
        "0x18001114c IsSupportedPPIOperation",
        "0x18000f880 GetDependencies",
        "0x1800133c8 VerifyVdevVersion",
        "0x18000f3c4 DefineNvRamForEkCert",
        "0x180011fe4 RenewEkCert",
        "0x1800111ac LogEkPubHash",
        "0x18000c62c DefineNvIndex",
        "0x18000d490 UndefineNvIndex",
        "0x18000d700 WriteNvIndex",
        "0x18000c864 Tpm2Clear",
        "0x18000c9f4 Tpm2ClearControl",
        "0x18000cb8c Tpm2GetPcrSha384Enabled",
        "0x18000cd74 Tpm2HierarchyControl",
        "0x18000cf88 Tpm2ResetDevice",
        "0x18000d104 Tpm2SetPcrBanks",
        "0x18000a00c RpcVTpmExecuteCommand",
        "0x18000a06c RpcVTpmInitialize",
        "0x1800137f0 RpcPersistVTpmDataCallback",
        "0x1800156d0 TpmApiCallvTpm",
        "0x18001c518 TpmApiCallbackTpmCall",
        "0x18001c4a0 TpmApiPlatformW8TbsSubmit",
        "0x180018e34 TPMW8_COMMAND_Execute",
        "0x180011e40 QueryInterface_VTpmDevice",
        "0x180011020 InnerQueryInterface",
        "0x180012b74 SetVirtualMachineId",
        "0x18000f7a0 FinishReservingResources",
        "0x180011ed0 QuiesceSelf_overload1",
        "0x180014a88 QuiesceSelf_overload2",
        "0x180011468 NotifyUnprepared",
        "0x180013f50 NotifyUnregistered",
        "0x1800134e8 VmEventReportCommon",
        "0x180012d00 StartDisableOptimizations",
        "0x180013010 StartReservingResources",
        "0x18000f810 FreeReservedResources",
        "0x180014a60 QueryInterface_classobj",
        "0x180014780 InnerQueryInterface_classobj",
        "0x180011e70 QueryInterface_adjustor256",
        "0x18001090c _dup_marker"
    };

    long[] VTABLES = {
        0x18001f1b0L, 0x18001f1e8L, 0x18001f238L, 0x18001f270L, 0x18001f2a8L,
        0x180025608L, 0x180025638L, 0x1800256f0L, 0x180025728L, 0x180025760L
    };

    long[] XREF_TARGETS = {
        0x180012d68L, // StartIo
        0x18000f604L, // ExecuteTpmCommandFromGuest
        0x180013690L, // s_ExecuteTpmCommand
        0x180013810L, // MapSharedMemory
        0x180013a60L, 0x180013ba0L, 0x180013cc0L, 0x180013db0L, // Notify*
        0x180011de4L, // ProcessPPIOperations
        0x18000f538L, // ExecutePendingPPI
        0x1800137f0L, // RpcPersistVTpmDataCallback
        0x180002860L, // NdrServerCallAll thunk
        0x180002870L, // NdrServerCall2 thunk
        0x18000ea10L, // CancelTpmCommand
        0x18000d3bcL, // TrustletExecuteCommand
        0x18000ec48L, // ConnectTrustlet
        0x180011fe4L, // RenewEkCert
        0x18000c62cL, 0x18000d490L, 0x18000d700L, // Define/Undefine/WriteNvIndex
        0x18000c864L, 0x18000c9f4L, 0x18000cd74L, 0x18000cf88L, 0x18000d104L, // Tpm2*
        0x18000b038L, // DllGetClassObject
        0x180014370L, // CreateInstance
        0x180010b88L, // InitializeDeviceStateRestore
        0x180011d10L, // PowerOnRestore
        0x180012904L, // Save_overload2
        0x180011800L, // PersistState
        0x180013cc0L, 0x180013db0L,
        0x18000f3c4L, // DefineNvRamForEkCert
        0x1800111acL, // LogEkPubHash
        0x1800134e8L, // VmEventReportCommon
        0x180012b74L, // SetVirtualMachineId
        0x18001c518L, // TpmApiCallbackTpmCall
        0x18001c4a0L, // TpmApiPlatformW8TbsSubmit
        0x180013f50L, // NotifyUnregistered
        0x180011468L, // NotifyUnprepared
        0x180011720L, // OnLastUserRemoved
        0x180014888L, // OnFirstUserAdded
        0x180018e34L  // TPMW8_COMMAND_Execute
    };

    void dumpXrefs(StringBuilder sb, Address target, String label) {
        sb.append("\n[XREFS-TO] " + label + " @ " + target + "\n");
        ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(target);
        boolean any = false;
        while (ri.hasNext()) {
            Reference r = ri.next();
            any = true;
            Function caller = currentProgram.getFunctionManager().getFunctionContaining(r.getFromAddress());
            String cn = caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "<no-func>";
            sb.append("  " + r.getReferenceType() + " from " + r.getFromAddress() + " in " + cn + "\n");
        }
        if (!any) sb.append("  <none>\n");
    }

    public void run() throws Exception {
        // 1. vtables
        StringBuilder sb = new StringBuilder();
        sb.append("========== VTABLES ==========\n");
        for (long v : VTABLES) {
            Address va = toAddr(v);
            sb.append("\n--- vtable @ " + va + " ---\n");
            for (int i = 0; i < 24; i++) {
                Address slot = va.add(i * 8L);
                long val = currentProgram.getMemory().getLong(slot);
                if (val == 0) { sb.append("  [" + i + "] 0\n"); continue; }
                Address fa = toAddr(val);
                Function f = currentProgram.getFunctionManager().getFunctionAt(fa);
                if (f == null) f = getFunctionContaining(fa);
                String sym = currentProgram.getSymbolTable().getPrimarySymbol(fa) != null ?
                    currentProgram.getSymbolTable().getPrimarySymbol(fa).getName() : "";
                sb.append("  [" + i + "] +" + (i * 8) + " -> " + fa + "  " + (f != null ? f.getName() : "?") + (sym.length() > 0 && f != null && !sym.equals(f.getName()) ? " (sym:" + sym + ")" : "") + "\n");
            }
        }

        // 2. xrefs
        sb.append("\n========== XREFS ==========\n");
        for (long t : XREF_TARGETS) {
            dumpXrefs(sb, toAddr(t), "target");
        }

        String out1 = OUT + "vtables_xrefs.txt";
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(out1), "UTF-8"))) { pw.print(sb); }
        println("WROTE " + out1);

        // 3. decompile all listed functions to individual files in decomp dir
        File dir = new File(OUT + "decomp");
        dir.mkdirs();
        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        di.setOptions(opts);
        di.openProgram(currentProgram);
        for (String line : DECOMP) {
            String[] parts = line.split(" ");
            Address a = toAddr(parts[0]);
            String name = parts[1];
            Function f = currentProgram.getFunctionManager().getFunctionAt(a);
            if (f == null) f = getFunctionContaining(a);
            StringBuilder one = new StringBuilder();
            one.append("// ===== " + name + " @ " + a + (f != null ? " (" + f.getName() + ")" : " (NO FUNC)") + " =====\n");
            if (f != null) {
                DecompileResults r = di.decompileFunction(f, 120, monitor);
                if (r != null && r.decompileCompleted()) one.append(r.getDecompiledFunction().getC());
                else one.append("// decompile failed: " + (r != null ? r.getErrorMessage() : "null"));
            } else {
                one.append("// no function at address");
            }
            File of = new File(dir, name.replace('/', '_') + ".c");
            try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(of), "UTF-8"))) { pw.print(one); }
        }
        di.dispose();
        println("DONE decomp " + DECOMP.length + " functions");
    }
}
