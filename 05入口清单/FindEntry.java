import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.pcode.*;
import ghidra.app.decompiler.*;
import java.util.*;

public class FindEntry extends GhidraScript {
    public void run() throws Exception {
        println("========== 入口分析: " + currentProgram.getName() + " ==========");

        // 1. PE 入口点 = DriverEntry
        Address ep = currentProgram.getImageBase().add(
            currentProgram.getExecutableFormat() != null ? 0 : 0);
        SymbolTable st = currentProgram.getSymbolTable();
        for (Symbol s : st.getSymbols("DriverEntry")) {
            println("[DriverEntry] " + s.getAddress());
        }
        // 找 entry point
        for (Address a : st.getExternalEntryPointIterator()) {
            Function f = currentProgram.getFunctionManager().getFunctionAt(a);
            if (f != null) println("[EntryPoint] " + a + "  " + f.getName());
        }

        // 2. 关键 API 的 xref
        String[] targets = {
            "VmbChannelInitSetProcessPacketCallbacks",
            "VmbChannelInitSetStateChangeCallbacks",
            "VmbChannelAllocate",
            "VmbChannelEnable",
            "StorPortInitialize",
            "VmbChannelRestoreFromBuffer",
            "VmbChannelSaveBegin"
        };
        for (String t : targets) {
            List<Symbol> syms = new ArrayList<>();
            st.getSymbols(t).forEachRemaining(syms::add);
            if (syms.isEmpty()) { println("[缺失] " + t); continue; }
            for (Symbol s : syms) {
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = currentProgram.getFunctionManager().getFunctionContaining(r.getFromAddress());
                    String cn = caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?";
                    println("[XREF] " + t + "  <-  " + cn + "  (at " + r.getFromAddress() + ")");
                }
            }
        }

        // 3. 函数统计
        FunctionIterator fi = currentProgram.getFunctionManager().getFunctions(true);
        int n = 0; while (fi.hasNext()) { fi.next(); n++; }
        println("[统计] 函数总数: " + n);
    }
}
