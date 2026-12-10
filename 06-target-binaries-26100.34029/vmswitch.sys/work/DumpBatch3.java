import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.util.*;
import java.io.*;
import java.util.regex.*;

public class DumpBatch3 extends GhidraScript {
    PrintWriter out;
    void p(String s){ out.println(s); }

    void decomp(DecompInterface di, Function f){
        DecompileResults r = di.decompileFunction(f, 240, monitor);
        if (r != null && r.decompileCompleted()) p(r.getDecompiledFunction().getC());
        else p("!! decompile failed for " + f.getName() + " @ " + f.getEntryPoint());
    }

    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmswitch.sys/work/dump_batch3.txt";
        out = new PrintWriter(new BufferedWriter(new FileWriter(outPath)));
        FunctionManager fmgr = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();

        p("=== FUNCTION FAMILIES: VmsIoctl / LibIoctl / VmsCdpNic / VmsVmPDPvt ===");
        Pattern pat = Pattern.compile("^(VmsIoctl|LibIoctl|VmsCdpNic|VmsVmPDPvt)");
        TreeMap<String,Address> fam = new TreeMap<>();
        FunctionIterator fi = fmgr.getFunctions(true);
        while (fi.hasNext()){
            Function f = fi.next();
            if (pat.matcher(f.getName()).find()) fam.put(f.getName()+"@"+f.getEntryPoint(), f.getEntryPoint());
        }
        for (String k : fam.keySet()) p("  " + k);

        p("\n=== DECOMPILATIONS ===");
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        String[] names = {
            "VmsIoctlInitialize", "VmsCdpCreate", "VmsCdpDeviceControl", "VmsCdpIsIoControlCodeValid",
            "VmsVmNicPvtHandleInitMessage", "VmsVmNicPvtVersion1HandleRndisSendMessage",
            "VmsVmNicPvtVersion5HandleOidQueryEx", "VmsVmNicPvtVersion5HandleSubChannelMessage",
            "VmsVmNicPvtVersion2HandleSendNdisConfigMessage", "VmsVmNicPvtVersion4HandleSwitchDataPathMessage",
            "VmsVmNicPvtVersion1HandleSendReceiveBufferMessage", "VmsVmNicPvtVersion1HandleSendSendBufferMessage",
            "VmsVmNicPvtVersion1HandleRevokeReceiveBufferMessage", "VmsVmNicPvtVersion1HandleSendNdisVersionMessage",
            "VmsNdkRequestRdmaForVmNic", "VmsExtMpNdisSwitchSetNblSource", "VmsCdpRead", "VmsCdpWrite"
        };
        int n = 0;
        for (String nm : names){
            List<Symbol> sl = new ArrayList<>();
            st.getSymbols(nm).forEachRemaining(sl::add);
            for (Symbol s : sl){
                Function f = fmgr.getFunctionAt(s.getAddress());
                if (f != null){
                    p("\n=== DECOMP: " + f.getName() + " @ " + f.getEntryPoint() + " ===");
                    decomp(di, f);
                    n++;
                } else {
                    p("\n=== MISSING FUNC: " + nm + " ===");
                }
            }
            if (sl.isEmpty()) p("\n=== MISSING SYMBOL: " + nm + " ===");
        }
        out.flush(); out.close(); di.dispose();
        println("WROTE: " + outPath + " decompiled " + n);
    }
}
