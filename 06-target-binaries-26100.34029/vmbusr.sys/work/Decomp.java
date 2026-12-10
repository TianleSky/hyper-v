import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Decomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        String workDir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmbusr.sys/work/";
        String mode = getScriptArgs().length > 0 ? getScriptArgs()[0] : "addr";

        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        opts.setMaxPayloadMBytes(64);
        di.setOptions(opts);
        di.openProgram(currentProgram);

        StringBuilder sb = new StringBuilder();
        if (mode.equals("addr")) {
            List<String> lines = Files.readAllLines(Paths.get(workDir + "decomp_targets.txt"));
            for (String line : lines) {
                line = line.trim();
                if (line.isEmpty() || line.startsWith("#")) continue;
                Address a = toAddr(line);
                Function f = getFunctionAt(a);
                if (f == null) f = getFunctionContaining(a);
                if (f == null) { sb.append("!! no func @ ").append(line).append("\n"); continue; }
                emit(di, sb, f);
            }
        } else {
            // name mode: exact function name per line
            List<String> lines = Files.readAllLines(Paths.get(workDir + "decomp_targets.txt"));
            for (String line : lines) {
                line = line.trim();
                if (line.isEmpty() || line.startsWith("#")) continue;
                boolean found = false;
                FunctionIterator fi = currentProgram.getFunctionManager().getFunctions(true);
                while (fi.hasNext()) {
                    Function f = fi.next();
                    if (f.getName().equals(line)) { emit(di, sb, f); found = true; break; }
                }
                if (!found) sb.append("!! no func named ").append(line).append("\n");
            }
        }
        di.dispose();
        try (PrintWriter pw = new PrintWriter(new FileWriter(workDir + "decomp_out.txt"))) {
            pw.print(sb);
        }
        println("[Decomp] wrote " + workDir + "decomp_out.txt  (" + sb.length() + " chars)");
    }

    private void emit(DecompInterface di, StringBuilder sb, Function f) throws Exception {
        sb.append("\n////////// ").append(f.getName(true)).append(" @ ").append(f.getEntryPoint()).append(" //////////\n");
        DecompileResults r = di.decompileFunction(f, 120, monitor);
        if (r != null && r.decompileCompleted()) {
            sb.append(r.getDecompiledFunction().getC());
        } else {
            sb.append("!! decompile failed: ").append(r != null ? String.valueOf(r.getErrorMessage()) : "null").append("\n");
        }
    }
}
