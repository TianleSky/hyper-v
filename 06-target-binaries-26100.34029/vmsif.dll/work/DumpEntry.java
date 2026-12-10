import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class DumpEntry extends GhidraScript {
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

    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmsif.dll/work/ghidra_dump.txt";
        out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        di = new DecompInterface();
        di.openProgram(currentProgram);
        fm = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();

        // export entry set
        Set<Long> exportAddrs = new HashSet<>();
        for (Address a : currentProgram.getSymbolTable().getExternalEntryPointIterator())
            exportAddrs.add(a.getOffset());

        // 1. Program info
        out.println("PROGRAM: " + currentProgram.getName() + " imageBase=" + currentProgram.getImageBase());
        int total = fm.getFunctionCount();
        int funnamed = 0;
        List<String> internalVmsIf = new ArrayList<>();
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            String n = f.getName();
            if (n.startsWith("FUN_")) funnamed++;
            else if ((n.startsWith("VmsIf") || n.contains("VmsManagement") || n.contains("ComVms"))
                     && !exportAddrs.contains(f.getEntryPoint().getOffset())) {
                internalVmsIf.add(f.getEntryPoint() + " " + n);
            }
        }
        out.println("FUNC_COUNT_TOTAL=" + total);
        out.println("FUNC_COUNT_UNNAMED=" + funnamed);
        out.println("FUNC_COUNT_INTERNAL_NAMED_NONEXPORT=" + internalVmsIf.size());
        for (String s : internalVmsIf) out.println("INTERNAL_FN " + s);

        // 2. Exports
        out.println("\n===== EXPORTS =====");
        List<Address> exps = new ArrayList<>();
        for (Address a : currentProgram.getSymbolTable().getExternalEntryPointIterator()) exps.add(a);
        exps.sort(Comparator.comparingLong(Address::getOffset));
        for (Address a : exps) {
            Function f = fm.getFunctionAt(a);
            out.println("EXPORT " + a + " " + (f != null ? f.getName() : "?"));
        }

        // 3. Xrefs to key imports
        String[] targets = {
            "DeviceIoControl", "CoRegisterClassObject", "EventRegister", "CreateThreadpoolTimer",
            "GetProcAddress", "CreateFileW", "EventWriteTransfer", "RegQueryValueExW"
        };
        out.println("\n===== IMPORT XREFS =====");
        for (String t : targets) {
            List<Symbol> syms = new ArrayList<>();
            st.getSymbols(t).forEachRemaining(syms::add);
            if (syms.isEmpty()) { out.println("[missing] " + t); continue; }
            for (Symbol s : syms) {
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
                boolean any = false;
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = fm.getFunctionContaining(r.getFromAddress());
                    out.println("XREF " + t + " <- " + (caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?") + " (at " + r.getFromAddress() + ")");
                    any = true;
                }
                if (!any) out.println("XREF " + t + " <- (none, maybe via thunk) at " + s.getAddress());
            }
        }

        // 4. Function-pointer tables in .rdata
        out.println("\n===== DISPATCH TABLES (.rdata) =====");
        Memory mem = currentProgram.getMemory();
        for (MemoryBlock b : mem.getBlocks()) {
            if (!b.getName().equals(".rdata")) continue;
            List<Address> run = new ArrayList<>();
            List<String> outLines = new ArrayList<>();
            Address cur = b.getStart();
            while (cur.compareTo(b.getEnd()) <= 0) {
                long prevOff = run.isEmpty() ? -100 : run.get(run.size()-1).getOffset();
                boolean consecutive = (cur.getOffset() - prevOff) == 8;
                Reference[] refs = getReferencesFrom(cur);
                String target = null;
                for (Reference r : refs) {
                    Function f = fm.getFunctionAt(r.getToAddress());
                    if (f != null) { target = f.getName() + "@0x" + r.getToAddress().getOffset(); break; }
                }
                if (target != null && (run.isEmpty() || consecutive)) {
                    run.add(cur);
                } else {
                    if (run.size() >= 3) emitTable(run, outLines);
                    run.clear();
                    if (target != null) run.add(cur);
                }
                cur = cur.add(8);
            }
            if (run.size() >= 3) emitTable(run, outLines);
            for (String l : outLines) out.println(l);
        }

        // 5. Key decompilations
        out.println("\n===== KEY DECOMPILES =====");
        List<Symbol> dllmains = new ArrayList<>();
        st.getSymbols("DllMain").forEachRemaining(dllmains::add);
        for (Symbol s : dllmains) out.println("DLLMAIN_SYMBOL " + s.getName() + " @ " + s.getAddress());
        dec(toAddr("0x180003850")); // PE entry (DllMain)
        String[] keys = {"VmsIfInitializeEventServer", "VmsIfShutdownEventServer", "VmsIfIoctlSendIoctl",
                         "VmsIfDriverOpen", "VmsIfRegisterHandle", "VmsIfIoctlGetOutputRecord"};
        for (String k : keys) {
            List<Symbol> syms = new ArrayList<>();
            st.getSymbols(k).forEachRemaining(syms::add);
            for (Symbol s : syms) dec(s.getAddress());
        }

        di.dispose();
        out.close();
        println("WROTE: " + outPath);
    }

    void emitTable(List<Address> run, List<String> outLines) {
        outLines.add("TABLE @ " + run.get(0) + " (" + run.size() + " entries):");
        for (Address ra : run) {
            String tg = "?";
            for (Reference r : getReferencesFrom(ra)) {
                Function f = fm.getFunctionAt(r.getToAddress());
                if (f != null) { tg = f.getName() + "@0x" + r.getToAddress().getOffset(); break; }
            }
            outLines.add("   [" + ra + "] -> " + tg);
        }
    }
}
