import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class ScanEntry extends GhidraScript {

    String outDir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/hvax64.exe/work/";

    boolean inExec(long v) {
        MemoryBlock b = currentProgram.getMemory().getBlock(toAddr(v));
        return b != null && b.isExecute();
    }

    public void run() throws Exception {
        Memory mem = currentProgram.getMemory();
        FunctionManager fm = currentProgram.getFunctionManager();
        long base = currentProgram.getImageBase().getOffset();
        long imgSize = currentProgram.getMaxAddress().getOffset() - currentProgram.getMinAddress().getOffset() + 1;
        println("IMAGE BASE=0x" + Long.toHexString(base) + " SIZE=0x" + Long.toHexString(imgSize));

        // ---- 1. blocks ----
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream(outDir + "ptrtables.txt"), "UTF-8"));
        List<MemoryBlock> dataBlocks = new ArrayList<>();
        for (MemoryBlock b : mem.getBlocks()) {
            String line = "BLOCK " + b.getName() + " 0x" + Long.toHexString(b.getStart().getOffset())
                + " - 0x" + Long.toHexString(b.getEnd().getOffset())
                + " exec=" + b.isExecute() + " init=" + b.isInitialized()
                + " size=0x" + Long.toHexString(b.getSize());
            println(line); pw.println(line);
            if (!b.isExecute() && b.isInitialized()) dataBlocks.add(b);
        }

        // ---- 2. scan data blocks for consecutive runs of code pointers ----
        pw.println();
        pw.println("===== pointer runs (len>=4, stride 8) =====");
        int totalTables = 0;
        for (MemoryBlock b : dataBlocks) {
            Address s = b.getStart();
            Address e = b.getEnd();
            // align start to 8
            long cur = s.getOffset();
            cur = (cur + 7) & ~7L;
            long end = e.getOffset();
            long runStart = -1;
            int runLen = 0;
            List<String> runDetail = new ArrayList<>();
            List<long[]> runs = new ArrayList<>();
            List<List<String>> runDetails = new ArrayList<>();
            while (cur + 8 <= end + 1) {
                long v = mem.getLong(toAddr(cur));
                boolean isPtr = (v >= base && v < base + imgSize) && inExec(v);
                if (isPtr) {
                    if (runLen == 0) runStart = cur;
                    runLen++;
                    Function f = fm.getFunctionAt(toAddr(v));
                    runDetail.add("    [" + (runLen - 1) + "] +0x" + Long.toHexString(cur - runStart)
                        + " -> 0x" + Long.toHexString(v)
                        + (f != null ? ("  " + f.getName() + " (len 0x" + Long.toHexString(f.getBody().getNumAddresses()) + ")") : "  (no func)"));
                } else {
                    if (runLen >= 4) { runs.add(new long[]{runStart, runLen}); runDetails.add(new ArrayList<>(runDetail)); }
                    runLen = 0; runDetail.clear();
                }
                cur += 8;
            }
            if (runLen >= 4) { runs.add(new long[]{runStart, runLen}); runDetails.add(new ArrayList<>(runDetail)); }
            for (int i = 0; i < runs.size(); i++) {
                long[] r = runs.get(i);
                totalTables++;
                // xrefs to table base
                StringBuilder xr = new StringBuilder();
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(toAddr(r[0]));
                while (ri.hasNext()) {
                    Reference ref = ri.next();
                    Function caller = fm.getFunctionContaining(ref.getFromAddress());
                    xr.append(ref.getFromAddress() + (caller != null ? "(" + caller.getName() + ")" : ""));
                    if (ri.hasNext()) xr.append(", ");
                }
                pw.println("TABLE 0x" + Long.toHexString(r[0]) + " (" + b.getName() + ") count=" + r[1]
                    + " xrefs=[ " + xr + " ]");
                for (String d : runDetails.get(i)) pw.println(d);
                pw.println();
            }
        }
        pw.println("TOTAL TABLES: " + totalTables);
        pw.close();
        println("TOTAL TABLES: " + totalTables);

        // ---- 3. dump all functions ----
        PrintWriter pf = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream(outDir + "functions.txt"), "UTF-8"));
        int n = 0;
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            n++;
            pf.println(f.getEntryPoint() + "  " + f.getName() + "  size=0x"
                + Long.toHexString(f.getBody().getNumAddresses()));
        }
        pf.close();
        println("FUNCTIONS: " + n);
    }
}
