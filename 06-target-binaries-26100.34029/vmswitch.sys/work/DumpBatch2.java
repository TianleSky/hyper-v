import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.scalar.Scalar;
import ghidra.app.decompiler.*;
import java.util.*;
import java.io.*;
import java.util.regex.*;

public class DumpBatch2 extends GhidraScript {
    PrintWriter out;
    void p(String s){ out.println(s); }

    String fname(Address a){
        Function f = currentProgram.getFunctionManager().getFunctionAt(a);
        return f == null ? "?" : f.getName()+"@"+f.getEntryPoint();
    }

    void decomp(DecompInterface di, Function f){
        DecompileResults r = di.decompileFunction(f, 180, monitor);
        if (r != null && r.decompileCompleted()) p(r.getDecompiledFunction().getC());
        else p("!! decompile failed for " + f.getName() + " @ " + f.getEntryPoint());
    }

    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmswitch.sys/work/dump_batch2.txt";
        out = new PrintWriter(new BufferedWriter(new FileWriter(outPath)));
        FunctionManager fmgr = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();
        ReferenceManager rm = currentProgram.getReferenceManager();

        p("=== 1. FUNCTION FAMILIES ===");
        String[] pats = {"^RndisDevHost", "^VmsVmNicPvtVersion", "^VmsNdk", "^PktCap", "^PktMon", "^VmsIoExt", "^VmsExtMppOid"};
        for (String patS : pats){
            Pattern pat = Pattern.compile(patS);
            p("\n[family " + patS + "]");
            FunctionIterator fi = fmgr.getFunctions(true);
            while (fi.hasNext()){
                Function f = fi.next();
                if (pat.matcher(f.getName()).find()) p("  " + f.getName() + "@" + f.getEntryPoint());
            }
        }

        p("\n=== 2. MEMORY QWORD DUMPS ===");
        Memory mem = currentProgram.getMemory();
        long[][] ranges = { {0x1401c4000L, 0x1401c4200L}, {0x1401fac40L, 0x1401fae00L}, {0x1401fa000L, 0x1401fa020L} };
        for (long[] rg : ranges){
            p("\n[dump " + Long.toHexString(rg[0]) + " .. " + Long.toHexString(rg[1]) + "]");
            for (long a = rg[0]; a < rg[1]; a += 8){
                Address ad = toAddr(a);
                long v = mem.getLong(ad);
                String resolved = "";
                if (v >= 0x140000000L && v < 0x140300000L) resolved = fname(toAddr(v));
                p("  +" + Long.toHexString(a - rg[0]) + " (" + ad + "): 0x" + Long.toHexString(v) + (resolved.isEmpty() ? "" : "  -> " + resolved));
            }
        }

        p("\n=== 3. CODE REFS TO DISPATCH TABLES ===");
        long[] tables = { 0x1401c40e0L, 0x1401fac50L, 0x1401fac40L, 0x1401fa028L, 0x1401fa9c0L, 0x1401faba0L };
        for (long t : tables){
            p("\n[refs to " + Long.toHexString(t) + "]");
            ReferenceIterator ri = rm.getReferencesTo(toAddr(t));
            while (ri.hasNext()){
                Reference r = ri.next();
                Function c = fmgr.getFunctionContaining(r.getFromAddress());
                p("  " + r.getFromAddress() + " [" + r.getReferenceType() + "] in " + (c==null?"?":c.getName()+"@"+c.getEntryPoint()));
            }
        }

        p("\n=== 4. VmsCdCtlDeviceObjectInternal REFS ===");
        List<Symbol> syms = new ArrayList<>();
        st.getSymbols("VmsCdCtlDeviceObjectInternal").forEachRemaining(syms::add);
        for (Symbol s : syms){
            p("symbol at " + s.getAddress());
            ReferenceIterator ri = rm.getReferencesTo(s.getAddress());
            while (ri.hasNext()){
                Reference r = ri.next();
                Function c = fmgr.getFunctionContaining(r.getFromAddress());
                p("  " + r.getFromAddress() + " [" + r.getReferenceType() + "] in " + (c==null?"?":c.getName()+"@"+c.getEntryPoint()));
            }
        }

        p("\n=== 5. MAJORFUNCTION-STYLE STORES (disp 0x60..0x160, src=func) ===");
        InstructionIterator ii = currentProgram.getListing().getInstructions(true);
        int cnt = 0;
        while (ii.hasNext()){
            Instruction insn = ii.next();
            String mn = insn.getMnemonicString().toUpperCase();
            if (!(mn.startsWith("MOV") || mn.startsWith("LEA") || mn.startsWith("XCHG"))) continue;
            Object[] ops = insn.getOpObjects(0);
            if (ops == null || ops.length == 0) continue;
            Object op0 = ops[0];
            if (!(op0 instanceof Address)) continue;
            Address memOp = (Address) op0;
            long off = memOp.getOffset();
            if (off < 0x60 || off > 0x160) continue;
            boolean refsFunc = false;
            for (Reference r : insn.getReferencesFrom()){
                if (r.getReferenceType().isData() && fmgr.getFunctionAt(r.getToAddress()) != null) refsFunc = true;
            }
            if (!refsFunc) continue;
            Function c = fmgr.getFunctionContaining(insn.getAddress());
            p("  " + insn.getAddress() + " " + insn.toString() + "  in " + (c==null?"?":c.getName()+"@"+c.getEntryPoint()));
            cnt++;
        }
        p("(found " + cnt + ")");

        p("\n=== 6. DECOMPILATIONS ===");
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);

        LinkedHashSet<Function> todo = new LinkedHashSet<>();
        String[] names = {
            "VmsVmNicPvtKmclProcessPacket", "VmsVmNicPvtKmclChannelOpened", "VmsCdInitialize",
            "VmsProxyOpenDevice", "RndisDevHostHandleInitializeMessage", "VmsExtMpOidRequest",
            "VmsExtFilterOidRequest", "VmsPtNicOidRequestComplete", "VmsVmNicPvtVersion1HandleReceiveBufferMessage"
        };
        for (String n : names){
            List<Symbol> sl = new ArrayList<>();
            st.getSymbols(n).forEachRemaining(sl::add);
            for (Symbol s : sl){
                Function f = fmgr.getFunctionAt(s.getAddress());
                if (f != null) todo.add(f);
            }
        }
        // dynamic: containers of refs to the two dispatch tables
        for (long t : new long[]{0x1401c40e0L, 0x1401fac50L}){
            ReferenceIterator ri = rm.getReferencesTo(toAddr(t));
            while (ri.hasNext()){
                Reference r = ri.next();
                Function c = fmgr.getFunctionContaining(r.getFromAddress());
                if (c != null) todo.add(c);
            }
        }
        // NDK registration candidates
        FunctionIterator fi2 = fmgr.getFunctions(true);
        while (fi2.hasNext()){
            Function f = fi2.next();
            String n = f.getName();
            if (n.startsWith("VmsNdk") && (n.contains("Attach") || n.contains("Register") || n.contains("Initialize") || n.contains("Client"))) todo.add(f);
        }
        for (Function f : todo){
            p("\n=== DECOMP: " + f.getName() + " @ " + f.getEntryPoint() + " ===");
            decomp(di, f);
        }

        out.flush();
        out.close();
        di.dispose();
        println("WROTE: " + outPath + "  decompiled " + todo.size());
    }
}
