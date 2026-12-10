import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class DumpIoctl extends GhidraScript {
    PrintWriter out;
    DecompInterface di;
    FunctionManager fm;

    void decByName(String name) {
        List<Symbol> syms = new ArrayList<>();
        currentProgram.getSymbolTable().getSymbols(name).forEachRemaining(syms::add);
        for (Symbol s : syms) dec(s.getAddress());
    }

    void dec(Address a) {
        Function f = fm.getFunctionAt(a);
        if (f == null) { out.println("!! no function @ " + a); return; }
        out.println("\n////////// DECOMP " + f.getName() + " @ " + f.getEntryPoint() + " //////////");
        DecompileResults r = di.decompileFunction(f, 60, monitor);
        if (r != null && r.decompileCompleted())
            out.println(r.getDecompiledFunction().getC());
        else
            out.println("!! decompile failed");
    }

    void callersOf(String name) {
        List<Symbol> syms = new ArrayList<>();
        currentProgram.getSymbolTable().getSymbols(name).forEachRemaining(syms::add);
        for (Symbol s : syms) {
            out.println("\n===== CALLERS OF " + name + " @ " + s.getAddress() + " =====");
            Set<Function> seen = new LinkedHashSet<>();
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function caller = fm.getFunctionContaining(r.getFromAddress());
                if (caller != null) seen.add(caller);
            }
            for (Function f : seen) out.println("  CALLER " + f.getEntryPoint() + " " + f.getName());
            out.println("  TOTAL=" + seen.size());
        }
    }

    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmsif.dll/work/ghidra_dump2.txt";
        out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        di = new DecompInterface();
        di.openProgram(currentProgram);
        fm = currentProgram.getFunctionManager();

        // 1. IOCTL validity + core paths
        decByName("VmsIfpCoreIsIoctlValid");
        decByName("LibIoctlPrivSendIoctl");
        decByName("VmsIfDriverOpenRaw");
        decByName("VmsIfpIoPrepareEx2");
        decByName("VmsIfCapsQueryCapabilities");
        decByName("VmsIfLiteInitialize");
        decByName("DllMain");
        decByName("VmsManagementEventsServer::Connect");
        decByName("VmsManagementEventsServer::Disconnect");

        // 2. caller lists for the op-context preparation & execution helpers
        callersOf("VmsIfIoExecuteEx");
        callersOf("VmsIfIoctlSendIoctl");
        callersOf("VmsIfIoctlInitializeOperation");

        // 3. scan .rdata/.data for DWORD arrays that look like IOCTL codes (fmt: dev<16>|acc<14>|fn<2>|mth)
        out.println("\n===== IOCTL-LIKE DWORD ARRAYS =====");
        Memory mem = currentProgram.getMemory();
        for (MemoryBlock b : mem.getBlocks()) {
            if (!b.getName().equals(".rdata") && !b.getName().equals(".data")) continue;
            Address cur = b.getStart();
            while (cur.compareTo(b.getEnd()) <= 0) {
                try {
                    int v = mem.getInt(cur);
                    int dev = (v >> 16) & 0xffff;
                    int acc = (v >> 14) & 0x3;
                    int fn = (v >> 2) & 0xfff;
                    int mth = v & 0x3;
                    boolean ioctlShape = (dev >= 0x20 && dev <= 0x60) && mth <= 2 && fn >= 0x100;
                    if (ioctlShape) {
                        // count how many consecutive
                        int count = 0;
                        Address c2 = cur;
                        StringBuilder sb = new StringBuilder();
                        while (count < 200) {
                            int v2;
                            try { v2 = mem.getInt(c2); } catch (Exception e) { break; }
                            int d2 = (v2 >> 16) & 0xffff; int m2 = v2 & 0x3; int f2 = (v2 >> 2) & 0xfff;
                            if (!((d2 >= 0x20 && d2 <= 0x60) && m2 <= 2 && f2 >= 0x100)) break;
                            sb.append(String.format("0x%08X(acc=%d,fn=0x%03X,mth=%d) ", v2, acc, f2, mth));
                            count++;
                            c2 = c2.add(4);
                        }
                        if (count >= 4) {
                            out.println("IOCTL_TABLE @ " + cur + " (" + count + "):");
                            out.println("   " + sb);
                        }
                        cur = cur.add(4 * Math.max(count, 1));
                        continue;
                    }
                } catch (Exception e) { break; }
                cur = cur.add(4);
            }
        }

        di.dispose();
        out.close();
        println("WROTE: " + outPath);
    }
}
