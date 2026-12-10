import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DisasmBits extends GhidraScript {
    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/winhv.sys/work/disasm-bits.txt";
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));

        // 1. fothk section: disassemble first 256 bytes at RVA 0x5000
        Address fothk = toAddr("0x1c0005000");
        pw.println("===== fothk section @ 1c0005000 =====");
        disassemble(fothk);
        InstructionIterator ii = currentProgram.getListing().getInstructions(fothk, true);
        int cnt = 0;
        while (ii.hasNext() && cnt < 40) {
            Instruction i = ii.next();
            pw.println("  " + i.getAddress() + "  " + i.toString());
            cnt++;
        }

        // 2. Disassemble WinHvRetargetDeviceInterrupt to find control-word constant
        pw.println("\n===== WinHvRetargetDeviceInterrupt @ 1c00107c0 =====");
        Function f = currentProgram.getFunctionManager().getFunctionAt(toAddr("0x1c00107c0"));
        if (f != null) {
            InstructionIterator i2 = currentProgram.getListing().getInstructions(f.getBody(), true);
            while (i2.hasNext()) {
                Instruction i = i2.next();
                pw.println("  " + i.getAddress() + "  " + i.toString());
            }
        }

        // 3. DriverEntry bytes (1 byte function?)
        pw.println("\n===== DriverEntry @ 1c0012120 =====");
        Function de = currentProgram.getFunctionManager().getFunctionAt(toAddr("0x1c0012120"));
        if (de != null) {
            InstructionIterator i3 = currentProgram.getListing().getInstructions(de.getBody(), true);
            while (i3.hasNext()) {
                Instruction i = i3.next();
                pw.println("  " + i.getAddress() + "  " + i.toString());
            }
        }

        // 4. Call sites of hypercall macros
        pw.println("\n===== CALL SITES of hypercall macros =====");
        String[] targets = {"WinHvpSimplePoolHypercall_CallViaMacro", "WinHvpSpecialListRepHypercall",
                            "WinHvpHypercallRoutine", "WinHvpIsolatedHypercall", "WinHvpVariableHeaderHypercall"};
        for (String t : targets) {
            for (Symbol s : currentProgram.getSymbolTable().getSymbols(t)) {
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = currentProgram.getFunctionManager().getFunctionContaining(r.getFromAddress());
                    if (caller != null && r.getReferenceType().isCall()) {
                        pw.println("  " + t + "  <- " + caller.getName() + " (callsite " + r.getFromAddress() + ")");
                    }
                }
            }
        }
        pw.close();
        println("WROTE: " + outPath);
    }
}
