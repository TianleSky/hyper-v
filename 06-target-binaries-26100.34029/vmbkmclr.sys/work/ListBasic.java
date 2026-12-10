import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class ListBasic extends GhidraScript {
    public void run() throws Exception {
        String outPath = getScriptArgs().length > 0 ? getScriptArgs()[0]
            : "D:\\Tools\\AI\\Msrc\\hyper-v\\06-target-binaries-26100.34029\\vmbkmclr.sys\\work\\basic.txt";
        PrintWriter out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));

        out.println("== Program: " + currentProgram.getName() + "  Lang: " + currentProgram.getLanguageID());
        out.println("== ImageBase: " + currentProgram.getImageBase());

        // 1. Entry points + named symbols status
        int named = 0, unnamed = 0;
        SymbolTable st = currentProgram.getSymbolTable();
        for (Address a : st.getExternalEntryPointIterator()) {
            Function f = currentProgram.getFunctionManager().getFunctionAt(a);
            out.println("[ExportEntry] " + a + "  " + (f != null ? f.getName() : "?"));
        }
        out.println("[PE-EntryPoint] " + currentProgram.getImageBase().add(currentProgram.getSymbolTable().getExternalEntryPointIterator().hasNext() ? 0 : 0));

        // 2. Function stats: named vs FUN_ prefixed
        FunctionIterator fi = currentProgram.getFunctionManager().getFunctions(true);
        List<String> all = new ArrayList<>();
        while (fi.hasNext()) {
            Function f = fi.next();
            all.add(f.getEntryPoint().toString() + " " + f.getName());
            if (f.getName().startsWith("FUN_") || f.getName().startsWith("thunk_FUN_")) unnamed++; else named++;
        }
        out.println("[Stats] total=" + all.size() + " named=" + named + " unnamed=" + unnamed);
        for (String s : all) out.println("[FUNC] " + s);

        // 3. DriverEntry + dispatch setup: find writes to MajorFunction offsets and key imports
        String[] targets = {
            "KeInitializeDpc", "KeInsertQueueDpc", "IoQueueWorkItem", "IoAllocateWorkItem",
            "KeInitializeTimer", "KeSetTimer", "KeCancelTimer",
            "IoRegisterPlugPlayNotification", "IoUnregisterPlugPlayNotificationEx",
            "IoGetDeviceObjectPointer", "IoBuildDeviceIoControlRequest", "IofCallDriver",
            "MmProbeAndLockPages", "IoBuildAsynchronousFsdRequest", "IoBuildPartialMdl",
            "ExRegisterCallback", "KeRegisterProcessorChangeCallback", "PsSetCreateProcessNotifyRoutine",
            "IoCreateDevice", "IoCreateSymbolicLink", "IofCompleteRequest"
        };
        for (String t : targets) {
            List<Symbol> syms = new ArrayList<>();
            st.getSymbols(t).forEachRemaining(syms::add);
            if (syms.isEmpty()) { out.println("[API] " + t + "  NOT-IMPORTED"); continue; }
            for (Symbol s : syms) {
                if (!s.isExternal()) continue;
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
                StringBuilder sb = new StringBuilder();
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = currentProgram.getFunctionManager().getFunctionContaining(r.getFromAddress());
                    sb.append((caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?") + "(at " + r.getFromAddress() + ") ");
                }
                out.println("[API-XREF] " + t + " IAT=" + s.getAddress() + " <- " + sb);
            }
        }
        out.close();
        println("ListBasic done -> " + outPath);
    }
}
