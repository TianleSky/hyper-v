import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.data.*;
import java.io.*;
import java.util.*;

public class DumpDetails extends GhidraScript {
    PrintWriter pw;
    Memory mem;
    FunctionManager fm;
    SymbolTable st;

    String guidAt(Address a) {
        try {
            byte[] b = new byte[16];
            mem.getBytes(a, b);
            int d1 = (b[0]&0xff) | ((b[1]&0xff)<<8) | ((b[2]&0xff)<<16) | ((b[3]&0xff)<<24);
            short d2 = (short)((b[4]&0xff) | ((b[5]&0xff)<<8));
            short d3 = (short)((b[6]&0xff) | ((b[7]&0xff)<<8));
            StringBuilder sb = new StringBuilder(String.format("{%08X-%04X-%04X-", d1, d2, d3));
            for (int i = 8; i < 10; i++) sb.append(String.format("%02X", b[i]));
            sb.append('-');
            for (int i = 10; i < 16; i++) sb.append(String.format("%02X", b[i]));
            sb.append('}');
            return sb.toString();
        } catch (Exception e) { return "?"; }
    }

    void xrefsTo(String label, Address t) {
        pw.println("=== XREFS " + label + " " + t + " ===");
        ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(t);
        boolean any = false;
        while (ri.hasNext()) {
            Reference r = ri.next();
            Address from = r.getFromAddress();
            Function cf = fm.getFunctionContaining(from);
            pw.println("  [" + r.getReferenceType() + "] " + from + " in " +
                (cf != null ? cf.getName() + " @ " + cf.getEntryPoint() : "(no func)"));
            any = true;
        }
        if (!any) pw.println("  (none)");
    }

    public void run() throws Exception {
        String base = getScriptArgs()[0];
        pw = new PrintWriter(new FileWriter(base + "/details.txt"));
        mem = currentProgram.getMemory();
        fm = currentProgram.getFunctionManager();
        st = currentProgram.getSymbolTable();

        // 1. global symbols of interest
        pw.println("######## GLOBAL SYMBOLS ########");
        SymbolIterator it = st.getAllSymbols(true);
        while (it.hasNext()) {
            Symbol s = it.next();
            String n = s.getName();
            if (s.getSymbolType() != SymbolType.FUNCTION &&
                (n.contains("ObjectMap") || n.contains("g_") || n.toLowerCase().contains("guid")
                 || n.contains("CLSID") || n.contains("vftable") || n.contains("Module") || n.contains("Iid")
                 || n.contains("IID") || n.contains("Interface"))) {
                pw.println(s.getAddress() + "\t" + s.getSymbolType() + "\t" + n);
            }
        }

        // 2. instruction-level data refs in COM functions to find CLSIDs/iids
        pw.println("######## DATA REFS IN COM FUNCS ########");
        String[] comFuncs = {"180006e14", "180006f84", "180007120", "18000da90", "18000dac0", "18000dad0", "180029558", "1800296d0"};
        for (String ca : comFuncs) {
            Address fa = toAddr(ca);
            Function f = fm.getFunctionAt(fa);
            if (f == null) continue;
            pw.println("---- " + f.getName() + " @ " + fa);
            InstructionIterator ii = currentProgram.getListing().getInstructions(f.getBody(), true);
            while (ii.hasNext()) {
                Instruction ins = ii.next();
                Reference[] refs = ins.getReferencesFrom();
                for (Reference r : refs) {
                    Address to = r.getToAddress();
                    Symbol s = st.getPrimarySymbol(to);
                    if (s != null && !s.getSymbolType().equals(SymbolType.FUNCTION))
                        pw.println("  " + ins.getAddress() + " " + ins + "  ->  " + to + " " + s.getName());
                    else if (s == null && r.getReferenceType().isData()) {
                        // check if GUID-shaped
                        String g = guidAt(to);
                        if (!g.equals("?")) pw.println("  " + ins.getAddress() + " " + ins + "  ->  " + to + " GUID? " + g);
                    }
                }
            }
        }

        // 3. vtable scan for key functions
        pw.println("######## VTABLE SCAN ########");
        String[] keys = {"OnReadCompletion", "OnMessageReceived", "OnMessageSent", "OnError",
                         "CreateInstance", "QueryInterface", "EvtReceived", "TryProcessMessage",
                         "Save", "Restore", "PowerOnRestore", "CreateProtocolHandler", "DispatchTask",
                         "SendProtocolMessage", "SetState", "QueueReceiveJob", "CompletionDispatcher",
                         "PipePause", "PipeResume", "TerminateWorkCallback", "FastDispatchWorkCallback"};
        MemoryBlock rdata = null;
        for (MemoryBlock b : currentProgram.getMemory().getBlocks()) if (b.getName().equals(".rdata")) rdata = b;
        if (rdata != null) {
            Address a = rdata.getStart();
            while (a.compareTo(rdata.getEnd()) <= 0) {
                try {
                    long v = mem.getLong(a);
                    if (v >= 0x180001000L && v < 0x180090000L) {
                        Function f = fm.getFunctionAt(toAddr(v));
                        if (f != null) {
                            String fn = f.getName();
                            for (String k : keys) {
                                if (fn.contains(k)) {
                                    StringBuilder sb = new StringBuilder();
                                    Address start = a.subtract(0x20);
                                    for (int j = 0; j < 18; j++) {
                                        Address slot = start.add(8L * j);
                                        try {
                                            long sv = mem.getLong(slot);
                                            Function sf = fm.getFunctionAt(toAddr(sv));
                                            if (sf != null) {
                                                sb.append("  " + slot + " [" + j + "] -> " + sf.getName() + " @ " + sv + (slot.equals(a) ? "   <== KEY" : "") + "\n");
                                            }
                                        } catch (Exception e) {}
                                    }
                                    pw.println("-- hit " + fn + " @ slot " + a + ":\n" + sb);
                                    break;
                                }
                            }
                        }
                    }
                } catch (Exception e) {}
                a = a.add(8);
            }
        }

        // 4. xrefs for entry functions
        pw.println("######## XREFS ########");
        String[] xtargets = {
            "180031d94:VMBusPipeIO_OnReadCompletion",
            "18001bd80:DynMemDevice_OnMessageReceived",
            "18001ba70:DynMemDevice_OnError",
            "18001be50:DynMemDevice_OnMessageSent",
            "18002c5a4:PH_OnMessageReceived",
            "180012a28:DynMemDevice_ctor",
            "18003068c:VMBusPipeIO_ctor",
            "1800296d0:ClassFactory_CreateInstance",
            "180015a98:CreateProtocolHandler",
            "180016ee0:FastDispatchWorkCallback",
            "18001ea30:PipeConnectionTimerCallback",
            "18002d130:PH_Restore",
            "18002d770:PH_Save",
            "180023074:Dev_Restore",
            "180023b00:Dev_Save",
            "18001fb70:PowerOnRestore",
            "180032154:PipePause",
            "180032368:PipeResume"
        };
        for (String xt : xtargets) {
            String[] p = xt.split(":");
            xrefsTo(p[1], toAddr(p[0]));
        }

        pw.close();
        println("[DONE] DumpDetails");
    }
}
