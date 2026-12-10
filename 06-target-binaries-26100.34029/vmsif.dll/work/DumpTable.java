import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class DumpTable extends GhidraScript {
    PrintWriter out;
    DecompInterface di;
    FunctionManager fm;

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

    void decByNameContaining(String frag) {
        SymbolIterator it = currentProgram.getSymbolTable().getAllSymbols(true);
        List<Symbol> matches = new ArrayList<>();
        while (it.hasNext()) {
            Symbol s = it.next();
            if (s.getName().contains(frag)) matches.add(s);
        }
        for (Symbol s : matches) {
            out.println("SYMBOL_MATCH " + s.getName() + " @ " + s.getAddress() + " (" + s.getSymbolType() + ")");
        }
    }

    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmsif.dll/work/ghidra_dump3.txt";
        out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        di = new DecompInterface();
        di.openProgram(currentProgram);
        fm = currentProgram.getFunctionManager();
        Memory mem = currentProgram.getMemory();

        // 1. IOCTL descriptor table @ .data 0x1800430d0, 113 entries x 6 DWORDs
        out.println("===== VMSIF_IO_DESCRIPTOR TABLE @ 0x1800430d0 (113 entries x 6 dwords) =====");
        Address base = toAddr("0x1800430d0");
        for (int i = 0; i < 113; i++) {
            Address ea = base.add(i * 24);
            int[] d = new int[6];
            boolean allZero = true;
            for (int j = 0; j < 6; j++) { d[j] = mem.getInt(ea.add(j * 4)); if (d[j] != 0) allZero = false; }
            if (allZero) { out.println(String.format("[%02d] @ %s ALL ZERO", i, ea)); continue; }
            int code = d[0], code2 = d[1];
            out.println(String.format("[%02d] @ %s  IOCTL=0x%08X  IOCTL2=0x%08X  d2=0x%08X d3=0x%08X d4=0x%08X d5=0x%08X",
                i, ea, code, code2, d[2], d[3], d[4], d[5]));
        }

        // 2. check what data follows the table (descriptor referenced fields +0x80,+0x90 = dwords 32,36)
        out.println("\n===== extra qwords after table =====");
        for (int i = 113; i < 130; i++) {
            Address ea = base.add(i * 24);
            long q = mem.getLong(ea);
            if (q != 0) out.println(String.format("@%s qword=0x%016X", ea, q));
        }

        // 3. Event server: symbols containing Connect / AtlComModule / ObjectMap
        out.println("\n===== SYMBOLS CONTAINING Connect =====");
        decByNameContaining("Connect");
        out.println("\n===== SYMBOLS CONTAINING ClassObject or ObjectMap or EventServer =====");
        decByNameContaining("ClassObject");
        decByNameContaining("ObjectMap");
        decByNameContaining("EventServer");

        // 4. callers of AtlComModuleRegisterClassObjects
        List<Symbol> syms = new ArrayList<>();
        currentProgram.getSymbolTable().getSymbols("AtlComModuleRegisterClassObjects").forEachRemaining(syms::add);
        for (Symbol s : syms) {
            out.println("\n===== CALLERS OF AtlComModuleRegisterClassObjects @ " + s.getAddress() + " =====");
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
            Set<Address> callers = new LinkedHashSet<>();
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function caller = fm.getFunctionContaining(r.getFromAddress());
                if (caller != null) callers.add(caller.getEntryPoint());
            }
            for (Address a : callers) out.println("  CALLER " + a + " " + fm.getFunctionAt(a).getName());
        }

        // 5. decompile the icmp + sendstatus + audit exports (direction check)
        String[] names = {"VmsIfSwitchListenIcmpEcho", "VmsIfSwitchSendIcmpEcho", "VmsIfNicSendStatus",
                          "VmsIfSwitchShutdown", "VmsIfNicConnect", "VmsIfPortCreate", "VmsIfSwitchCreate"};
        for (String n : names) {
            List<Symbol> ss = new ArrayList<>();
            currentProgram.getSymbolTable().getSymbols(n).forEachRemaining(ss::add);
            for (Symbol s : ss) dec(s.getAddress());
        }

        di.dispose();
        out.close();
        println("WROTE: " + outPath);
    }
}
