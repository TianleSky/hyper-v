import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class ProbeSymbols extends GhidraScript {
    public void run() throws Exception {
        println("=== Probe: " + currentProgram.getName() + " ===");
        FunctionManager fm = currentProgram.getFunctionManager();
        int total = 0, named = 0, fun = 0;
        List<String> interesting = new ArrayList<>();
        for (Function f : fm.getFunctions(true)) {
            total++;
            String n = f.getName();
            if (n.startsWith("FUN_")) fun++; else named++;
            String ln = n.toLowerCase();
            if (ln.contains("vmbus") || ln.contains("vdev") || ln.contains("virtualdevice")
                || ln.contains("transport") || ln.contains("restore") || ln.contains("save")
                || ln.contains("driverentry") || ln.contains("dllmain") || ln.contains("dllgetclassobject")
                || ln.contains("createinstance") || ln.contains("queryinterface")) {
                if (interesting.size() < 400) interesting.add(f.getEntryPoint() + "  " + n);
            }
        }
        println("[STATS] total=" + total + " named=" + named + " fun_=" + fun);
        println("[EXPORTS]");
        for (Address a : currentProgram.getSymbolTable().getExternalEntryPointIterator()) {
            Function f = fm.getFunctionAt(a);
            println("  " + a + "  " + (f != null ? f.getName() : "?"));
        }
        println("[INTERESTING]");
        for (String s : interesting) println("  " + s);
        // external (imported) symbols of note
        println("[EXTLIBS]");
        int cnt = 0;
        for (SymbolIterator it = currentProgram.getSymbolTable().getExternalSymbols(); it.hasNext(); ) {
            Symbol s = it.next();
            String n = s.getName();
            if (n.contains("Threadpool") || n.contains("DeviceIoControl") || n.contains("CreateFile")
                || n.contains("NtOpenFile") || n.contains("CoTaskMemAlloc") || n.contains("Xml")) {
                println("  " + n + " @ " + s.getAddress());
            }
            cnt++;
        }
        println("[EXT_TOTAL] " + cnt);
    }
}
