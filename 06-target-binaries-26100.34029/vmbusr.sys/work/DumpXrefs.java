import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.util.*;
import java.io.*;

public class DumpXrefs extends GhidraScript {
    @Override
    public void run() throws Exception {
        FunctionManager fm = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();
        ReferenceManager rm = currentProgram.getReferenceManager();
        Memory mem = currentProgram.getMemory();

        println("[BLOCKS]");
        for (MemoryBlock b : mem.getBlocks()) {
            println("  " + b.getName() + "  " + b.getStart() + "-" + b.getEnd() +
                (b.isExecute() ? " X" : " D") + (b.isWrite() ? " W" : ""));
        }

        Set<String> prefixes = new HashSet<>(Arrays.asList("Vmb", "WinHv", "Hvl", "HvSocket", "Wdf", "WdfFunctionTable"));
        Set<String> exact = new HashSet<>(Arrays.asList(
            "PsCreateSystemThread", "PsCreateSystemThreadEx",
            "IoQueueWorkItem", "ExQueueWorkItem", "IoAllocateWorkItem",
            "KeInitializeDpc", "KeSetTimer", "KeSetTimerEx",
            "KeRegisterBugCheckReasonCallback", "PcwRegister", "EtwRegister",
            "IoWMIRegistrationControl", "MmGetSystemRoutineAddress"));

        // ---- 1. xrefs to imported APIs (match by symbol name, any namespace)
        println("[IMPORT-XREFS]");
        List<Symbol> all = new ArrayList<>();
        SymbolIterator it = st.getAllSymbols(true);
        while (it.hasNext()) all.add(it.next());
        for (Symbol s : all) {
            String n = s.getName();
            boolean hit = exact.contains(n);
            if (!hit) { for (String p : prefixes) if (n.startsWith(p)) { hit = true; break; } }
            if (!hit) continue;
            ReferenceIterator ri = rm.getReferencesTo(s.getAddress());
            List<String> callers = new ArrayList<>();
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function c = fm.getFunctionContaining(r.getFromAddress());
                callers.add("    at " + r.getFromAddress() + " <- " +
                    (c != null ? c.getName(true) + " @ " + c.getEntryPoint() : "?") +
                    " [" + r.getReferenceType() + "]");
            }
            if (callers.isEmpty()) continue;
            println("[XREF] " + n + " @ " + s.getAddress() + " (" + callers.size() + ")");
            for (String c : callers) println(c);
        }

        // ---- 2. data references to function entry points from ALL non-exec blocks, grouped
        Map<Long, List<long[]>> groups = new TreeMap<>();
        List<Function> funcs = new ArrayList<>();
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) funcs.add(fi.next());
        for (Function f : funcs) {
            if (f.isExternal() || f.isThunk()) continue;
            Address ea = f.getEntryPoint();
            ReferenceIterator ri = rm.getReferencesTo(ea);
            while (ri.hasNext()) {
                Reference r = ri.next();
                if (r.getReferenceType().isCall()) continue;
                Address from = r.getFromAddress();
                MemoryBlock b = mem.getBlock(from);
                if (b == null || b.isExecute()) continue;
                groups.computeIfAbsent(b.getStart().getOffset(), k -> new ArrayList<>())
                      .add(new long[]{ from.getOffset(), ea.getOffset() });
            }
        }
        println("[DATAREFS]");
        PrintWriter pw = new PrintWriter(new FileWriter("D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmbusr.sys/work/datarefs.txt"));
        for (List<long[]> recs : groups.values()) {
            recs.sort((x, y) -> Long.compare(x[0], y[0]));
            int i = 0;
            while (i < recs.size()) {
                long start = recs.get(i)[0], prev = start;
                List<String> members = new ArrayList<>();
                while (i < recs.size() && recs.get(i)[0] - prev <= 8) {
                    long[] r = recs.get(i);
                    Address from = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(r[0]);
                    Symbol s = st.getPrimarySymbol(from);
                    Function tf = fm.getFunctionAt(currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(r[1]));
                    members.add("  slot " + from + (s != null ? " (" + s.getName() + ")" : "") + " -> " +
                        (tf != null ? tf.getName(true) : "?") + " @ 0x" + Long.toHexString(r[1]));
                    prev = r[0]; i++;
                }
                if (members.size() >= 2) {
                    MemoryBlock b = mem.getBlock(currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(start));
                    String line = "[TABLE] @ 0x" + Long.toHexString(start) + " blk=" + (b != null ? b.getName() : "?") + "  (" + members.size() + " slots)";
                    println(line); pw.println(line);
                    for (String m : members) { println(m); pw.println(m); }
                }
            }
        }
        pw.close();
        println("[DONE]");
    }
}
