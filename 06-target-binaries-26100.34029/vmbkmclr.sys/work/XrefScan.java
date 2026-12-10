import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.scalar.Scalar;
import java.io.*;
import java.util.*;

public class XrefScan extends GhidraScript {
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String outPath = args[0];
        PrintWriter out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        FunctionManager fm = currentProgram.getFunctionManager();

        // Part 1: xrefs to specific function addresses (registration sites)
        out.println("==== PART 1: XREFS TO KEY INTERNAL FUNCTIONS ====");
        for (int i = 1; i < args.length; i++) {
            Address a = currentProgram.getAddressFactory().getAddress(args[i]);
            Function f = fm.getFunctionAt(a);
            out.println("--- " + (f != null ? f.getName() : "?") + " @ " + a);
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(a);
            boolean any = false;
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function caller = fm.getFunctionContaining(r.getFromAddress());
                out.println("    [" + r.getReferenceType() + "] from " + r.getFromAddress() +
                    " in " + (caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "(data/global)"));
                any = true;
            }
            if (!any) out.println("    (no references found)");
        }

        // Part 2: scan for IOCTL constants 0x3ec0xx in instruction operands
        out.println("==== PART 2: 0x3EC0xx CONSTANTS ====");
        AddressSetView all = currentProgram.getMemory().getLoadedAndInitializedAddressSet();
        InstructionIterator ii = currentProgram.getListing().getInstructions(all, true);
        while (ii.hasNext()) {
            Instruction ins = ii.next();
            for (int op = 0; op < ins.getNumOperands(); op++) {
                for (Object o : ins.getOpObjects(op)) {
                    if (o instanceof Scalar) {
                        long v = ((Scalar) o).getUnsignedValue();
                        if ((v & 0xFFFFF000L) == 0x3ec000L) {
                            Function f = fm.getFunctionContaining(ins.getAddress());
                            out.println("    " + ins.getAddress() + " " + ins + "   in " +
                                (f != null ? f.getName() + "@" + f.getEntryPoint() : "?"));
                        }
                    }
                }
            }
        }

        // Part 3: find all direct calls of every export (internal callers)
        out.println("==== PART 3: INTERNAL CALLERS OF EXPORTS ====");
        for (Address a : currentProgram.getSymbolTable().getExternalEntryPointIterator()) {
            Function f = fm.getFunctionAt(a);
            if (f == null) continue;
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(a);
            Set<String> callers = new TreeSet<>();
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function c = fm.getFunctionContaining(r.getFromAddress());
                if (c != null && c.getEntryPoint().getOffset() != a.getOffset()) {
                    callers.add(c.getName() + "@" + c.getEntryPoint());
                }
            }
            if (!callers.isEmpty()) {
                out.println("--- export " + f.getName() + " @" + a + " called internally by: " + callers);
            }
        }
        out.close();
        println("XrefScan done -> " + outPath);
    }
}
