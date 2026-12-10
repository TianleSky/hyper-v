import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.util.*;
import java.io.*;

public class DumpBatch4 extends GhidraScript {
    PrintWriter out;
    void p(String s){ out.println(s); }
    void decomp(DecompInterface di, Function f){
        DecompileResults r = di.decompileFunction(f, 240, monitor);
        if (r != null && r.decompileCompleted()) p(r.getDecompiledFunction().getC());
        else p("!! decompile failed for " + f.getName());
    }

    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmswitch.sys/work/dump_batch4.txt";
        out = new PrintWriter(new BufferedWriter(new FileWriter(outPath)));
        FunctionManager fmgr = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();
        ReferenceManager rm = currentProgram.getReferenceManager();

        p("=== ADDRESS RESOLUTION ===");
        String[] names = {
            "VmsVmNicPvtKmclProcessingComplete","VmsVmNicPvtKmclChannelClosed","VmsVmNicPvtKmclChannelSuspend",
            "VmsVmNicPvtKmclChannelStarted","VmsVmNicPvtKmclChannelSavePacket","VmsVmNicPvtKmclChannelRestorePacket",
            "VmsVmPDPvtKmclChannelOpened","VmsVmPDPvtKmclChannelClosed","VmsVmNicPvtKmclPdPacketSent",
            "VmsMpNicInitializeEx","VmsMpNicHaltEx","VmsMpNicDriverUnload","VmsMpNicPause","VmsMpNicRestart",
            "VmsMpNicOidRequest","VmsMpNicDirectOidRequest","VmsMpNicSendNetBufferLists","VmsMpNicReturnNetBufferLists",
            "VmsMpNicDevicePnPEvent","VmsMpNicAdapterShutdownEx","VmsMpNicSetOptionsHandler",
            "VmsMpNicOpenNDKAdapterHandler","VmsMpNicCloseNDKAdapterHandler",
            "VmsNdkOpenNDKAdapterHandler","VmsNdkCloseNDKAdapterHandler","VmsNdkHandleOidRequest","VmsNdkRequestRdmaForVmNic",
            "VmsVmNicPvtKmclPacketSent","RndisDevHostSetBuffers","RndisDevHostSetConfig","RndisDevHostRestore","RndisDevHostSave",
            "VmsExtMppOidSwitchNicSaveHandler","VmsExtMppOidSwitchNicRestoreHandler",
            "VmsCdpNicBeginSaveVmNic","VmsCdpNicContinueSaveVmNic","VmsCdpNicEndSaveVmNic","VmsCdpNicRestoreVmNic",
            "VmsStartPD","VmsVmPDCreateQueue","VmsVmNicMorph","VmsVmNicRestore","VmsProxyRegister","VmsCdNicProxyRegister",
            "VmsVmNicChannelInitializeCallbacks","VmsVmPDPvtAllocateChannel","VmsVmNicChannelAllocateSubChannels",
            "VmsDriverUnload","VmsUninitializeDriver","VmsCdpClose","VmsExtMppOidSwitchNicOidRequestHandler"
        };
        for (String n : names){
            List<Symbol> sl = new ArrayList<>();
            st.getSymbols(n).forEachRemaining(sl::add);
            if (sl.isEmpty()) p("RESOLVE " + n + " = NOT FOUND");
            for (Symbol s : sl) p("RESOLVE " + n + " = " + s.getAddress());
        }

        p("\n=== REFS TO RndisDevHostSetBuffers/SetConfig ===");
        for (String n : new String[]{"RndisDevHostSetBuffers","RndisDevHostSetConfig"}){
            List<Symbol> sl = new ArrayList<>();
            st.getSymbols(n).forEachRemaining(sl::add);
            for (Symbol s : sl){
                ReferenceIterator ri = rm.getReferencesTo(s.getAddress());
                while (ri.hasNext()){
                    Reference r = ri.next();
                    Function c = fmgr.getFunctionContaining(r.getFromAddress());
                    p("  " + n + " <- " + r.getFromAddress() + " [" + r.getReferenceType() + "] in " + (c==null?"?":c.getName()+"@"+c.getEntryPoint()));
                }
            }
        }

        p("\n=== DECOMP: VmsMpNicInitializeEx ===");
        List<Symbol> sl = new ArrayList<>();
        st.getSymbols("VmsMpNicInitializeEx").forEachRemaining(sl::add);
        for (Symbol s : sl){
            Function f = fmgr.getFunctionAt(s.getAddress());
            if (f != null) decomp(di(), f);
        }
        p("\n=== DECOMP: VmsStartPD ===");
        sl = new ArrayList<>();
        st.getSymbols("VmsStartPD").forEachRemaining(sl::add);
        for (Symbol s : sl){
            Function f = fmgr.getFunctionAt(s.getAddress());
            if (f != null) decomp(di(), f);
        }

        out.flush(); out.close();
        println("WROTE: " + outPath);
    }
    DecompInterface _di;
    DecompInterface di(){ if (_di == null){ _di = new DecompInterface(); try { _di.openProgram(currentProgram); } catch (Exception e) {} } return _di; }
}
