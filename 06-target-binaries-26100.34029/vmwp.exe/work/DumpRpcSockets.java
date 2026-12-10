import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.io.*;
import java.util.*;

public class DumpRpcSockets extends GhidraScript {
    String[] socketImports = {
        "WSAEventSelect", "WSAPoll", "WSARecv", "WSASend", "WSAIoctl",
        "recv", "ioctlsocket", "WSAGetOverlappedResult", "WSAEnumNetworkEvents"
    };
    long[] rpcDataAddrs = {
        0x140269d98L, 0x140269e50L, 0x140274978L, 0x140274980L,
        0x140277774L, 0x140277778L
    };

    public void run() throws Exception {
        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmwp.exe/work/rpc_sockets.txt";
        FunctionManager fm = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();
        PrintWriter pw = new PrintWriter(new BufferedWriter(new FileWriter(out)));

        pw.println("========== SOCKET IMPORT USERS ==========");
        for (String t : socketImports) {
            pw.println("\n--- " + t + " ---");
            SymbolIterator it = st.getSymbols(t);
            List<Symbol> syms = new ArrayList<>();
            it.forEachRemaining(syms::add);
            for (Symbol s : syms) {
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function c = fm.getFunctionContaining(r.getFromAddress());
                    pw.println("  " + r.getFromAddress() + " <- " + (c != null ? c.getName() + " @ " + c.getEntryPoint() : "<no fn>"));
                }
            }
        }

        pw.println("\n========== RPC DISPATCH DATA ==========");
        Memory mem = currentProgram.getMemory();
        for (long da : rpcDataAddrs) {
            Address a = toAddr(Long.toHexString(da));
            pw.println("\n--- data @ " + a.toString() + " ---");
            for (int i = 0; i < 8; i++) {
                Address pa = a.add(i * 8);
                long v = -1;
                try { v = mem.getLong(pa); } catch (Exception e) { break; }
                if (v == 0 || v == -1) { pw.println("  [" + i + "] null/invalid"); continue; }
                Address ta = toAddr(Long.toHexString(v));
                Function f = fm.getFunctionAt(ta);
                String nm = (f != null) ? f.getName() + " @ " + f.getEntryPoint() : ("<data?>");
                Data d = currentProgram.getListing().getDataAt(ta);
                if (f == null && d != null) nm = "DATA: " + d.getLabel() + " @ " + ta;
                pw.println("  [" + i + "] -> 0x" + Long.toHexString(v) + "  " + nm);
            }
            // follow likely DispatchTable: also dump 24 pointers at first pointer target
            try {
                long v0 = mem.getLong(a);
                if (v0 > 0x140000000L && v0 < 0x141000000L) {
                    pw.println("  >> dumping 40 ptrs at first target " + toAddr(Long.toHexString(v0)) + ":");
                    for (int i = 0; i < 40; i++) {
                        Address pa = toAddr(Long.toHexString(v0)).add(i * 8);
                        long v;
                        try { v = mem.getLong(pa); } catch (Exception e) { break; }
                        if (v == 0) { pw.println("    [" + i + "] NULL (end?)"); break; }
                        Address ta = toAddr(Long.toHexString(v));
                        Function f = fm.getFunctionAt(ta);
                        pw.println("    [" + i + "] -> " + (f != null ? f.getName() + " @ " + f.getEntryPoint() : "0x" + Long.toHexString(v)));
                    }
                }
            } catch (Exception e) { pw.println("  follow failed: " + e); }
        }
        pw.close();
        println("[DumpRpcSockets] wrote " + out);
    }
}
