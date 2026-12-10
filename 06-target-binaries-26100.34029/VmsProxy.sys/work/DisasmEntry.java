import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DisasmEntry extends GhidraScript {

    @Override
    public void run() throws Exception {
        String outDir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/VmsProxy.sys/work";
        Program p = currentProgram;
        FunctionManager fm = p.getFunctionManager();

        // 1) raw disassembly of DriverEntry + entry + DeviceControl
        String[] toDisasm = {"14000b078", "14000b010", "1400012c0"};
        StringBuilder sb = new StringBuilder();
        for (String t : toDisasm) {
            Address a = toAddr(t);
            Function f = fm.getFunctionAt(a);
            if (f == null) { sb.append("no func at " + t + "\n"); continue; }
            sb.append("\n===== DISASM " + f.getName() + " @ " + f.getEntryPoint() + " =====\n");
            InstructionIterator ii = p.getListing().getInstructions(f.getBody(), true);
            while (ii.hasNext()) {
                Instruction ins = ii.next();
                sb.append(ins.getAddress() + "  " + ins.toString() + "\n");
            }
        }
        writeFile(outDir + "/disasm_key.txt", sb.toString());

        // 2) xrefs to every named function in the program
        StringBuilder xr = new StringBuilder();
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            if (f.isThunk()) continue;
            ReferenceIterator ri = p.getReferenceManager().getReferencesTo(f.getEntryPoint());
            List<String> refs = new ArrayList<>();
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function caller = fm.getFunctionContaining(r.getFromAddress());
                String cn = caller != null ? caller.getName() : "?";
                refs.add(r.getFromAddress() + " in " + cn + " [" + r.getReferenceType() + "]");
            }
            xr.append(f.getName() + " @ " + f.getEntryPoint() + "  <-  " +
                (refs.isEmpty() ? "(no xrefs)" : String.join("; ", refs)) + "\n");
        }
        writeFile(outDir + "/func_xrefs.txt", xr.toString());

        println("DONE DisasmEntry");
    }

    private void writeFile(String path, String content) throws IOException {
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(path), "UTF-8"))) {
            pw.print(content);
        }
        println("WROTE: " + path);
    }
}
