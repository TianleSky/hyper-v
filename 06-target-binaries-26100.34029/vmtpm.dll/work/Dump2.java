import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class Dump2 extends GhidraScript {
    public void run() throws Exception {
        StringBuilder sb = new StringBuilder();
        // find g_ObjectMap symbol
        SymbolTable st = currentProgram.getSymbolTable();
        Address objMap = null;
        for (Iterator<Symbol> it = st.getAllSymbols(true).iterator(); it.hasNext();) {
            Symbol s = it.next();
            if (s.getName().startsWith("g_ObjectMap")) { objMap = s.getAddress(); sb.append("[g_ObjectMap] " + s.getAddress() + "\n"); break; }
        }
        if (objMap == null) {
            // search for data xref source from DllGetClassObject: &g_ObjectMap referenced at ~0x18000b060
            objMap = toAddr(0x180035900L);
            sb.append("[g_ObjectMap] symbol not found; guessing\n");
        }
        if (objMap != null) {
            sb.append("--- g_ObjectMap dump (8 entries x 6 qwords) ---\n");
            for (int e = 0; e < 8; e++) {
                sb.append("entry " + e + ":\n");
                for (int q = 0; q < 6; q++) {
                    long v = currentProgram.getMemory().getLong(objMap.add((long)e * 48 + q * 8));
                    String extra = "";
                    if (v >= 0x180000000L && v < 0x180100000L) {
                        Function f = currentProgram.getFunctionManager().getFunctionAt(toAddr(v));
                        Data d = currentProgram.getListing().getDataAt(toAddr(v));
                        extra = " -> " + (f != null ? "FUNC " + f.getName() : (d != null ? "DATA " + d.getLabel() : "?"));
                    }
                    sb.append("  +" + (e * 48 + q * 8) + " = 0x" + Long.toHexString(v) + extra + "\n");
                }
            }
        }

        // RPC client stub info at 0x18001fa10 and server tables near 0x18001f0d0-0x18001f120
        long[][] regions = {
            {0x18001f090L, 0x18001f190L},
            {0x18001f9d0L, 0x18001fa50L},
            {0x180020760L, 0x1800207d0L},
            {0x180020900L, 0x180020960L}
        };
        for (long[] r : regions) {
            sb.append("\n--- raw qwords " + Long.toHexString(r[0]) + ".." + Long.toHexString(r[1]) + " ---\n");
            for (long a = r[0]; a < r[1]; a += 8) {
                long v = currentProgram.getMemory().getLong(toAddr(a));
                String extra = "";
                if (v >= 0x180000000L && v < 0x180100000L) {
                    Function f = currentProgram.getFunctionManager().getFunctionAt(toAddr(v));
                    Data d = currentProgram.getListing().getDataAt(toAddr(v));
                    extra = " -> " + (f != null ? "FUNC " + f.getName() : (d != null ? "DATA " + d.getLabel() : "raw:" + Long.toHexString(currentProgram.getMemory().getLong(toAddr(v)))));
                }
                sb.append("  " + Long.toHexString(a) + " = 0x" + Long.toHexString(v) + extra + "\n");
            }
        }

        // GUID-shaped raw data in .rdata around RPC interface: scan 0x18001f1a0-0x18001f9d0 for 'InterfaceId'-like labels
        sb.append("\n--- labels in .rdata 0x18001f000-0x18001fa50 ---\n");
        DataIterator di = currentProgram.getListing().getDefinedData(true);
        while (di.hasNext()) {
            Data d = di.next();
            long off = d.getAddress().getOffset();
            if (off >= 0x18001f000L && off <= 0x18001fa50L) {
                sb.append("  " + d.getAddress() + "  " + d.getLabel() + "  (" + d.getDataType().getName() + ")\n");
            }
            if (off > 0x18001fa50L) break;
        }

        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmtpm.dll/work/objectmap_rpc.txt";
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(out), "UTF-8"))) { pw.print(sb); }
        println("WROTE " + out);
    }
}
