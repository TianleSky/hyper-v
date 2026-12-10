import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.io.*;

/** Find ProtocolStateTable symbol, dump its function pointers; also dump DAT_14001d008 transition table. */
public class DumpStateTable extends GhidraScript {
    public void run() throws Exception {
        String outDir = "D:\\Tools\\AI\\Msrc\\hyper-v\\06-target-binaries-26100.34029\\storvsp.sys\\work";
        PrintWriter out = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream(outDir + "\\statetable.txt", true), "UTF-8"));
        FunctionManager fm = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();
        Memory mem = currentProgram.getMemory();
        long base = currentProgram.getImageBase().getOffset();

        SymbolIterator it = st.getSymbols("ProtocolStateTable");
        Address tabAddr = null;
        while (it.hasNext()) {
            Symbol s = it.next();
            out.println("SYMBOL " + s.getName() + " @ " + s.getAddress());
            tabAddr = s.getAddress();
        }
        if (tabAddr != null) {
            for (int i = 0; i < 24; i++) {
                Address a = tabAddr.add(i * 8L);
                long v = mem.getLong(a);
                if (v >= base && v < base + 0x200000) {
                    Address tgt = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(v, true);
                    Function f = fm.getFunctionAt(tgt);
                    out.println("STATE[" + (i/4) + "][" + (i%4) + "] " + a + " -> " + (f != null ? f.getName() + "@" + tgt : Long.toHexString(v)));
                } else {
                    out.println("STATE[" + (i/4) + "][" + (i%4) + "] " + a + " -> (0 or non-image: " + Long.toHexString(v) + ")");
                }
            }
        }
        // transition table DAT_14001d008 - dump as dwords (state ids)
        Address tt = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(0x14001d008L, true);
        out.println("TRANSITION TABLE @ 14001d008 (dwords):");
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < 64; i++) {
            int v = mem.getInt(tt.add(i * 4L));
            sb.append(v).append(' ');
        }
        out.println(sb.toString());
        out.close();
        println("DumpStateTable done");
    }
}
