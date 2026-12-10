import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class ScanAll extends GhidraScript {

    @Override
    public void run() throws Exception {
        String outDir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/VmsProxy.sys/work";

        Program p = currentProgram;
        println("PROGRAM: " + p.getName() + "  ImageBase: " + p.getImageBase());
        println("Source name: " + p.getDomainFile().getName());

        FunctionManager fm = p.getFunctionManager();
        List<Function> funcs = new ArrayList<>();
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) funcs.add(fi.next());
        println("TOTAL FUNCTIONS: " + funcs.size());

        // 1) full function list
        StringBuilder listSb = new StringBuilder();
        for (Function f : funcs) {
            listSb.append(String.format("%s  %s  %s%n",
                f.getEntryPoint(), f.getName(), f.isThunk() ? "(thunk)" : ""));
        }
        writeFile(outDir + "/funcs.txt", listSb.toString());

        // 2) decompile ALL functions into one file
        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        di.setOptions(opts);
        di.openProgram(p);
        StringBuilder all = new StringBuilder();
        int done = 0;
        for (Function f : funcs) {
            if (f.isThunk()) continue;
            all.append("\n/* ================ " + f.getName() + " @ " + f.getEntryPoint() + " ================ */\n");
            DecompileResults r = di.decompileFunction(f, 120, monitor);
            if (r != null && r.decompileCompleted()) {
                all.append(r.getDecompiledFunction().getC());
            } else {
                all.append("/* DECOMPILE FAILED: " + (r != null ? r.getErrorMessage() : "null") + " */\n");
            }
            done++;
        }
        di.dispose();
        writeFile(outDir + "/decomp_all.c.txt", all.toString());
        println("DECOMPILED: " + done + " functions -> decomp_all.c.txt");

        // 3) xrefs to interesting imports / data
        String[] targets = {
            "IoCreateDevice", "IoCreateDeviceSecure", "IoCreateSymbolicLink",
            "IoRegisterDriverReinitialization", "IoWMIRegistrationControl",
            "MmGetSystemRoutineAddress", "IofCompleteRequest", "IoDeleteDevice",
            "IoIsWdmVersionAvailable", "IoValidateDeviceIoControlAccess",
            "ZwSetSecurityObject", "ZwQuerySecurityObject",
            "RtlAddAccessAllowedAce", "RtlInitializeSid", "RtlSubAuthoritySid",
            "RtlLengthRequiredSid", "SeExports",
            "EtwRegisterClassicProvider", "EtwUnregister",
            "WmiTraceMessage", "WmiQueryTraceInformation", "PsGetVersion",
            "ExAllocatePool2", "ExAllocatePoolWithTag", "KeSetEvent", "KeWaitForSingleObject"
        };
        SymbolTable st = p.getSymbolTable();
        StringBuilder xr = new StringBuilder();
        for (String t : targets) {
            List<Symbol> syms = new ArrayList<>();
            st.getSymbols(t).forEachRemaining(syms::add);
            if (syms.isEmpty()) { xr.append("[no symbol] " + t + "\n"); continue; }
            for (Symbol s : syms) {
                xr.append("XREF TO " + t + " @ " + s.getAddress() + "\n");
                ReferenceIterator ri = p.getReferenceManager().getReferencesTo(s.getAddress());
                boolean any = false;
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = fm.getFunctionContaining(r.getFromAddress());
                    String cn = caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?";
                    xr.append("    from " + r.getFromAddress() + " in " + cn + "  (" + r.getReferenceType() + ")\n");
                    any = true;
                }
                if (!any) xr.append("    (no refs)\n");
            }
        }
        writeFile(outDir + "/xrefs.txt", xr.toString());

        // 4) DriverEntry image entry points
        StringBuilder eps = new StringBuilder();
        for (Address a : st.getExternalEntryPointIterator()) {
            Function f = fm.getFunctionAt(a);
            eps.append("EntryPoint " + a + "  " + (f != null ? f.getName() : "?") + "\n");
        }
        for (Symbol s : st.getSymbols("DriverEntry")) {
            eps.append("DriverEntry symbol: " + s.getAddress() + "\n");
        }
        writeFile(outDir + "/entrypoints.txt", eps.toString());

        println("DONE ScanAll");
    }

    private void writeFile(String path, String content) throws IOException {
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(path), "UTF-8"))) {
            pw.print(content);
        }
        println("WROTE: " + path);
    }
}
