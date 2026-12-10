import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DumpEntry extends GhidraScript {
    @Override
    public void run() throws Exception {
        String workDir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmbusr.sys/work/";
        println("=== Program: " + currentProgram.getName() + "  ImageBase: " + currentProgram.getImageBase());
        println("=== Metadata: " + currentProgram.getMetadata());

        FunctionManager fm = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();
        ReferenceManager rm = currentProgram.getReferenceManager();

        // ---- 1. full function inventory -> file
        int total = 0, named = 0;
        PrintWriter pw = new PrintWriter(new FileWriter(workDir + "functions.txt"));
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            total++;
            String n = f.getName(true);
            if (!f.getName().startsWith("FUN_")) named++;
            pw.printf("%s  %-5s %s%n", f.getEntryPoint(),
                f.isExternal() ? "EXT" : (f.isThunk() ? "THK" : ""), n);
        }
        pw.close();
        println("[STAT] total_functions=" + total + " named=" + named);

        // ---- 2. PE entry points
        for (Address a : st.getExternalEntryPointIterator()) {
            Function f = fm.getFunctionAt(a);
            println("[PE-EP] " + a + "  " + (f != null ? f.getName() : "?"));
        }

        // ---- 3. xrefs to interesting imported/external functions
        Set<String> prefixes = new HashSet<>(Arrays.asList("Vmb", "WinHv", "Hvl", "HvSocket", "Wdf"));
        Set<String> exact = new HashSet<>(Arrays.asList(
            "PsCreateSystemThread", "PsCreateSystemThreadEx",
            "IoQueueWorkItem", "ExQueueWorkItem", "IoAllocateWorkItem",
            "KeInitializeDpc", "KeInsertQueueDpc", "KeSetTimer", "KeSetTimerEx",
            "KeRegisterBugCheckReasonCallback", "PcwRegister", "EtwRegister",
            "IoWMIRegistrationControl", "KeInitializeQueue", "SeAssignSecurity",
            "SeAccessCheck", "MmGetSystemRoutineAddress",
            "WdfVersionBind", "WdfVersionBindClass", "WdfLdrQueryInterface",
            "ObOpenObjectByPointer", "IoGetDeviceObjectPointer",
            "PsCreateSystemThreadEx", "KeSetSystemGroupAffinityThread"));

        List<Function> exts = new ArrayList<>();
        FunctionIterator fi2 = fm.getFunctions(true);
        while (fi2.hasNext()) {
            Function f = fi2.next();
            if (f.isExternal()) exts.add(f);
        }
        println("[IMPORTS] external functions known: " + exts.size());
        for (Function f : exts) {
            String n = f.getName();
            boolean hit = exact.contains(n);
            if (!hit) for (String p : prefixes) if (n.startsWith(p)) { hit = true; break; }
            if (!hit) continue;
            ReferenceIterator ri = rm.getReferencesTo(f.getExternalLocation().getAddress() != null
                ? f.getExternalLocation().getAddress() : f.getEntryPoint());
            List<String> callers = new ArrayList<>();
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function c = fm.getFunctionContaining(r.getFromAddress());
                callers.add("    at " + r.getFromAddress() + "  <- " +
                    (c != null ? c.getName(true) + " @ " + c.getEntryPoint() : "?"));
            }
            println("[XREF] " + n + "  (" + callers.size() + " refs)");
            for (String s : callers) println(s);
        }

        // ---- 4. function pointers stored in data (callback tables / config structs)
        Memory mem = currentProgram.getMemory();
        List<long[]> recs = new ArrayList<>();
        Map<Long, String> targetName = new HashMap<>();
        Map<Long, String> fromBlock = new HashMap<>();
        FunctionIterator fi3 = fm.getFunctions(true);
        while (fi3.hasNext()) {
            Function f = fi3.next();
            if (f.isExternal()) continue;
            Address ea = f.getEntryPoint();
            ReferenceIterator ri = rm.getReferencesTo(ea);
            while (ri.hasNext()) {
                Reference r = ri.next();
                if (r.getReferenceType().isCall()) continue;
                Address from = r.getFromAddress();
                MemoryBlock b = mem.getBlock(from);
                if (b == null || b.isExecute()) continue;
                String bn = b.getName();
                if (!bn.equals(".data") && !bn.equals(".rdata") && !bn.equals("PAGE") && !bn.equals("DATA")) continue;
                recs.add(new long[]{ from.getOffset(), ea.getOffset() });
                targetName.put(ea.getOffset(), f.getName(true));
                fromBlock.put(from.getOffset(), bn);
            }
        }
        recs.sort((x, y) -> Long.compare(x[0], y[0]));
        // group consecutive data slots (stride <= 8)
        List<String> groupOut = new ArrayList<>();
        int i = 0;
        while (i < recs.size()) {
            long start = recs.get(i)[0], prev = start;
            List<String> members = new ArrayList<>();
            while (i < recs.size() && recs.get(i)[0] - prev <= 8) {
                long[] r = recs.get(i);
                Address from = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(r[0]);
                Symbol s = st.getPrimarySymbol(from);
                members.add("    slot " + from + " (" + fromBlock.get(r[0]) + (s != null ? ", " + s.getName() : "") + ") -> " + targetName.get(r[1]) + " @ 0x" + Long.toHexString(r[1]));
                prev = r[0];
                i++;
            }
            if (members.size() >= 2) {
                groupOut.add("[TABLE] @ 0x" + Long.toHexString(start) + "  (" + members.size() + " slots)");
                groupOut.addAll(members);
            }
        }
        PrintWriter tw = new PrintWriter(new FileWriter(workDir + "callback_tables.txt"));
        for (String s : groupOut) { tw.println(s); println(s); }
        tw.close();
        println("[DONE] callback tables written");
    }
}
