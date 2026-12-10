import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;
import java.util.regex.*;

public class ScanDispatch extends GhidraScript {

    String outDir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/hvax64.exe/work/";

    public void run() throws Exception {
        FunctionManager fm = currentProgram.getFunctionManager();
        InstructionIterator it = currentProgram.getListing().getInstructions(true);

        PrintWriter pw = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream(outDir + "indirect.txt"), "UTF-8"));

        Pattern pIndexed = Pattern.compile("\\*0x8");
        Pattern pBracket = Pattern.compile("\\[");
        Map<String, List<String>> tableSites = new TreeMap<>();
        int totalIndirect = 0;

        while (it.hasNext()) {
            Instruction i = it.next();
            FlowType ft = i.getFlowType();
            if (ft == null || !(ft.isCall() || ft.isJump()) || !ft.isComputed()) continue;
            String txt = i.toString();
            totalIndirect++;
            Function f = fm.getFunctionContaining(i.getAddress());
            String fn = f != null ? f.getName() + "@" + f.getEntryPoint() : "?";
            Address[] flows = i.getFlows();
            if (pIndexed.matcher(txt).find() || (pBracket.matcher(txt).find() && flows.length == 0)) {
                pw.println("SITE " + i.getAddress() + "  " + fn);
                pw.println("      " + txt);
                // try to extract table base: hex constant in the bracket
                Matcher m = Pattern.compile("0x[0-9a-fA-F]+").matcher(txt);
                long lastConst = Long.MIN_VALUE;
                while (m.find()) { try { lastConst = Long.parseLong(m.group().substring(2), 16); } catch (Exception e) {} }
                if (lastConst > 0 && lastConst < 0x400000) {
                    String key = "0x" + Long.toHexString(lastConst);
                    tableSites.computeIfAbsent(key, k -> new ArrayList<>()).add(
                        i.getAddress() + "  " + fn + "  " + txt);
                }
            } else if (flows.length >= 5) {
                // switch jump table
                pw.println("SWITCH " + i.getAddress() + "  " + fn + "  targets=" + flows.length);
                pw.println("      " + txt);
            }
        }
        pw.println();
        pw.println("TOTAL computed call/jmp sites: " + totalIndirect);
        pw.println();
        pw.println("===== table bases used by indexed dispatch =====");
        for (Map.Entry<String, List<String>> e : tableSites.entrySet()) {
            pw.println("TABLEBASE " + e.getKey() + "  sites=" + e.getValue().size());
            for (String s : e.getValue()) pw.println("    " + s);
        }
        pw.close();
        println("done, computed sites=" + totalIndirect + ", tablebases=" + tableSites.size());
    }
}
