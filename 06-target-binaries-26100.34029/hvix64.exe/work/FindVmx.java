import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class FindVmx extends GhidraScript {
    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/hvix64.exe/work/vmx-instrs.txt";
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        Set<String> want = new HashSet<>(Arrays.asList(
            "VMXON","VMXOFF","VMCLEAR","VMLAUNCH","VMRESUME","VMPTRLD","VMPTRST","VMREAD","VMWRITE",
            "INVEPT","INVVPID","VMCALL","VMFUNC","MONITOR","MWAIT","PAUSE","RDTSCP","XSETBV","WBINVD","INVD"));
        InstructionIterator it = currentProgram.getListing().getInstructions(true);
        Map<String,Integer> counts = new TreeMap<>();
        while (it.hasNext()) {
            Instruction ins = it.next();
            String m = ins.getMnemonicString().toUpperCase();
            if (want.contains(m)) {
                counts.merge(m, 1, Integer::sum);
                Function f = getFunctionContaining(ins.getAddress());
                pw.println(m + "\t" + ins.getAddress() + "\t" + (f != null ? f.getName() + "@" + f.getEntryPoint() : "?"));
            }
        }
        for (Map.Entry<String,Integer> e : counts.entrySet())
            pw.println("[SUMMARY] " + e.getKey() + " x" + e.getValue());
        pw.close();
        println("WROTE " + outPath);
    }
}
