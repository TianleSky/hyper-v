import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;
import java.util.regex.*;

public class DumpNames extends GhidraScript {
    PrintWriter out;
    DecompInterface di;
    FunctionManager fm;
    Memory mem;

    String readWCStr(Address a, int maxChars) {
        StringBuilder sb = new StringBuilder();
        try {
            for (int i = 0; i < maxChars; i++) {
                byte lo = mem.getByte(a.add(i * 2));
                byte hi = mem.getByte(a.add(i * 2 + 1));
                if (lo == 0 && hi == 0) break;
                if (hi != 0 || lo < 0x20 || lo > 0x7e) { return sb.toString(); }
                sb.append((char)(lo & 0xff));
            }
        } catch (Exception e) { }
        return sb.toString();
    }

    void dec(Address a) {
        Function f = fm.getFunctionAt(a);
        if (f == null) { out.println("!! no function @ " + a); return; }
        out.println("\n////////// DECOMP " + f.getName() + " @ " + f.getEntryPoint() + " //////////");
        DecompileResults r = di.decompileFunction(f, 90, monitor);
        if (r != null && r.decompileCompleted())
            out.println(r.getDecompiledFunction().getC());
        else
            out.println("!! decompile failed");
    }

    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmsif.dll/work/ghidra_dump5.txt";
        out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        di = new DecompInterface();
        di.openProgram(currentProgram);
        fm = currentProgram.getFunctionManager();
        mem = currentProgram.getMemory();

        // 1. wide-string names of all IOCTL descriptors
        out.println("===== IOCTL DESCRIPTOR NAMES (utf16) =====");
        Address base = toAddr("0x1800430d0");
        for (int i = 0; i < 113; i++) {
            Address ea = base.add(i * 24);
            int v1 = mem.getInt(ea);
            int v2 = mem.getInt(ea.add(4));
            long namePtr = mem.getLong(ea.add(8));
            String name = namePtr != 0 ? readWCStr(toAddr(namePtr), 96) : "";
            out.println(String.format("[%02d] v1=0x%08X v2=0x%08X name=\"%s\"", i, v1, v2, name));
        }

        // 2. enumerator family + remaining wrappers decompile
        String[] targets = {
            "VmsIfNicEnumerateEx", "VmsIfPortEnumerateLearnedMacAddresses", "VmsIfExecMonitorOpsGet",
            "VmsIfNicSendStatus", "VmsIfNicConnectEx", "VmsIfSwitchSendIcmpEcho",
            "VmsIfIoEnumeratorPrepareEx", "VmsIfIoEnumeratorExecuteEx", "VmsIfIoEnumeratorPrepareEx2",
            "VmsIfNicEnumerate", "VmsIfPortEnumerate", "VmsIfSwitchEnumerate", "VmsIfProcsEnumerate",
            "VmsIfNicConnect", "VmsIfPortCreate", "VmsIfSwitchCreate", "VmsIfSwitchDelete",
            "VmsIfConnectCallback_placeholder", "VmsManagementEventsServer::Connect",
        };
        for (String n : targets) {
            List<Symbol> ss = new ArrayList<>();
            currentProgram.getSymbolTable().getSymbols(n).forEachRemaining(ss::add);
            for (Symbol s : ss) dec(s.getAddress());
        }

        // also decompile by-address the Connect/ConnectCallback pair
        dec(toAddr("0x180015964"));
        dec(toAddr("0x180015a34"));

        di.dispose();
        out.close();
        println("WROTE: " + outPath);
    }
}
