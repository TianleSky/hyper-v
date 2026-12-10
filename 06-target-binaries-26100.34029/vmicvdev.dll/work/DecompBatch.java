import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;
import java.util.regex.*;

public class DecompBatch extends GhidraScript {
    public void run() throws Exception {
        String[] patterns = {
            "ICVdev", "ICKvp", "ICVss", "ICParent", "ICTransport", "IcCore",
            "Vmbus", "Marshal", "DllGetClassObject", "DllRegisterServer",
            "DllUnregisterServer", "DllCanUnloadNow", "DllMain", "DllMainCRTStartup",
            "PowerOn", "PowerOff", "PowerDown", "::Save", "::Restore", "Delete",
            "KvpExchangePairTable", "GuestOSInfo", "IpAddressInformation",
            "::Run", "::Connect", "Callback", "Recv", "Receive", "ReadFile",
            "WriteFile", "Dispatch", "ProcessMessage", "HandleMessage", "OnMessage",
            "Negotiate", "Enumerate", "Stage", "PairTable", "Freeze", "Thaw",
            "Backup", "Cluster", "AutoRecover", "HotBackup", "DirectMapped"
        };
        List<Pattern> pats = new ArrayList<>();
        for (String s : patterns) pats.add(Pattern.compile(Pattern.quote(s), Pattern.CASE_INSENSITIVE));

        String BASE = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmicvdev.dll/work/";
        new File(BASE + "decomp").mkdirs();
        FunctionManager fm = currentProgram.getFunctionManager();
        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        di.setOptions(opts);
        di.openProgram(currentProgram);

        PrintWriter idx = new PrintWriter(new FileWriter(BASE + "decomp_index.txt"));
        int n = 0, cap = 400;
        FunctionIterator fi = fm.getFunctions(true);
        List<Function> picked = new ArrayList<>();
        while (fi.hasNext()) {
            Function f = fi.next();
            String nm = f.getName();
            for (Pattern pt : pats) {
                if (pt.matcher(nm).find()) { picked.add(f); break; }
            }
        }
        picked.sort(Comparator.comparing(Function::getEntryPoint));
        for (Function f : picked) {
            if (n >= cap) { println("[CAP] stopped at " + cap); break; }
            try {
                DecompileResults r = di.decompileFunction(f, 90, monitor);
                String code = (r != null && r.decompileCompleted()) ? r.getDecompiledFunction().getC() : "!! decompile failed";
                String safe = f.getName().replaceAll("[^A-Za-z0-9_]", "_");
                if (safe.length() > 90) safe = safe.substring(0, 90);
                String fn = BASE + "decomp/" + String.format("%08x", f.getEntryPoint().getOffset()) + "_" + safe + ".c";
                try (PrintWriter pw = new PrintWriter(new FileWriter(fn))) { pw.print(code); }
                idx.println(String.format("%08x", f.getEntryPoint().getOffset()) + "  " + f.getName() + "  -> " + fn);
                n++;
            } catch (Exception e) {
                println("[ERR] " + f.getName() + ": " + e.getMessage());
            }
        }
        idx.close();
        di.dispose();
        println("[DECOMP] wrote " + n + " files to work/decomp/");
    }
}
