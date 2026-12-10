import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.data.*;
import ghidra.app.decompiler.*;
import java.util.*;

public class List1 extends GhidraScript {
    public void run() throws Exception {
        println("=== PROGRAM: " + currentProgram.getName() + "  imageBase=" + currentProgram.getImageBase());

        SymbolTable st = currentProgram.getSymbolTable();
        FunctionManager fm = currentProgram.getFunctionManager();

        // 1. entry point & DriverEntry
        for (Address a : st.getExternalEntryPointIterator()) {
            Function f = fm.getFunctionAt(a);
            println("[EntryPt] " + a + "  " + (f != null ? f.getName() : "?"));
        }

        // 2. all functions with names, marked if external/import
        println("--- ALL FUNCTIONS ---");
        int n = 0;
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            n++;
            String src = f.getSymbol().getSource().toString();
            println(String.format("[%04d] %s  %s  src=%s", n, f.getEntryPoint(), f.getName(), src));
        }
        println("--- TOTAL FUNCTIONS: " + n + " ---");

        // 3. external (imported) symbols
        println("--- IMPORTED (EXTERNAL) SYMBOLS ---");
        SymbolIterator si = st.getAllSymbols(true);
        int extCount = 0;
        while (si.hasNext()) {
            Symbol s = si.next();
            if (s.getAddress().isExternalAddress() || s.getAddress().isMemoryAddress()) {
                if (s.getAddress().isExternalAddress()) {
                    extCount++;
                    println("[EXT] " + s.getAddress() + "  " + s.getName() + "  (" + s.getParentNamespace().getName() + ")");
                }
            }
        }

        // 4. xrefs to each external symbol
        println("--- XREFS TO IMPORTS ---");
        si = st.getAllSymbols(true);
        while (si.hasNext()) {
            Symbol s = si.next();
            if (!s.getAddress().isExternalAddress()) continue;
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
            List<String> callers = new ArrayList<>();
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function caller = fm.getFunctionContaining(r.getFromAddress());
                callers.add((caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?") + "@" + r.getFromAddress() + ":" + r.getReferenceType());
            }
            println("[XREF] " + s.getName() + "  <- " + callers);
        }

        // 5. DriverObject->MajorFunction writes (offset 0x70 from DRIVER_OBJECT) — find functions receiving DriverObject
        println("--- DATA refs to known dispatch-ish tables done; see dump script ---");
    }
}
