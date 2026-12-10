import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.data.*;
import java.io.*;
import java.util.*;

public class Inventory extends GhidraScript {
    public void run() throws Exception {
        StringBuilder sb = new StringBuilder();
        Program p = currentProgram;
        sb.append("=== PROGRAM: " + p.getName() + "  imageBase=" + p.getImageBase() + " ===\n");

        // 1. Exports
        sb.append("\n--- EXPORTS ---\n");
        for (Address a : p.getSymbolTable().getExternalEntryPointIterator()) {
            Function f = p.getFunctionManager().getFunctionAt(a);
            sb.append("[EXPORT] " + a + "  " + (f != null ? f.getName() : "?") + "\n");
        }

        // 2. Function count + named vs FUN_
        FunctionIterator fi = p.getFunctionManager().getFunctions(true);
        int total = 0, named = 0, fun = 0, thunk = 0;
        List<String> namedList = new ArrayList<>();
        while (fi.hasNext()) {
            Function f = fi.next();
            total++;
            if (f.isThunk()) { thunk++; }
            String n = f.getName();
            if (n.startsWith("FUN_")) fun++;
            else { named++; namedList.add(f.getEntryPoint() + "  " + n + (f.isThunk() ? "  [thunk]" : "")); }
        }
        sb.append("\n[STAT] totalFunctions=" + total + " named=" + named + " unnamedFUN_=" + fun + " thunks=" + thunk + "\n");

        // 3. All non-FUN_ function names (symbol-loaded names)
        sb.append("\n--- NAMED FUNCTIONS ---\n");
        for (String s : namedList) sb.append(s + "\n");

        // 4. vtable-ish data symbols
        sb.append("\n--- VTABLE SYMBOLS ---\n");
        SymbolIterator si = p.getSymbolTable().getAllSymbols(true);
        while (si.hasNext()) {
            Symbol s = si.next();
            String n = s.getName();
            if (n.contains("??_7") || n.contains("vftable")) {
                sb.append("[VTABLE] " + s.getAddress() + "  " + n + "\n");
            }
        }

        // 5. RTTI type descriptors -> class names
        sb.append("\n--- RTTI TYPE DESCRIPTORS ---\n");
        DataIterator di = p.getListing().getDefinedData(true);
        while (di.hasNext()) {
            Data d = di.next();
            String n = d.getLabel();
            if (n != null && (n.contains("type_info") || n.contains("Type_Descriptor") || n.contains("TypeDescriptor"))) {
                String val = String.valueOf(d.getValue());
                sb.append("[RTTI] " + d.getAddress() + "  " + n + "  " + val.substring(0, Math.min(160, val.length())) + "\n");
            }
        }

        // 6. Strings >= 5 chars
        sb.append("\n--- STRINGS ---\n");
        DataIterator di2 = p.getListing().getDefinedData(true);
        while (di2.hasNext()) {
            Data d = di2.next();
            if (d.getValue() instanceof String) {
                String v = (String) d.getValue();
                if (v.length() >= 5) {
                    sb.append("[STR] " + d.getAddress() + "  " + v.replace("\n", "\\n").replace("\r", "") + "\n");
                }
            }
        }

        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmtpm.dll/work/inventory.txt";
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(out), "UTF-8"))) { pw.print(sb); }
        println("WROTE: " + out + "  functions=" + total + " named=" + named);
    }
}
