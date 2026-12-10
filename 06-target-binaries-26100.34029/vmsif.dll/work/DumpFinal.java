import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;
import java.util.regex.*;

public class DumpFinal extends GhidraScript {
    PrintWriter out;
    DecompInterface di;
    FunctionManager fm;
    Memory mem;

    String readCStr(Address a, int max) {
        StringBuilder sb = new StringBuilder();
        try {
            for (int i = 0; i < max; i++) {
                byte b = mem.getByte(a.add(i));
                if (b == 0) break;
                if (b < 0x20 || b > 0x7e) return sb.toString();
                sb.append((char)(b & 0xff));
            }
        } catch (Exception e) { return sb.toString(); }
        return sb.toString();
    }

    List<String> ioctlCodesIn(Function f) {
        DecompileResults r = di.decompileFunction(f, 90, monitor);
        List<String> codes = new ArrayList<>();
        if (r == null || !r.decompileCompleted()) { codes.add("!!DECOMP_FAIL"); return codes; }
        String c = r.getDecompiledFunction().getC();
        Matcher m = Pattern.compile("0x22[0-9a-fA-F]{4}").matcher(c);
        Set<String> seen = new LinkedHashSet<>();
        while (m.find()) seen.add(m.group());
        codes.addAll(seen);
        return codes;
    }

    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmsif.dll/work/ghidra_dump4.txt";
        out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outPath), "UTF-8"));
        di = new DecompInterface();
        di.openProgram(currentProgram);
        fm = currentProgram.getFunctionManager();
        mem = currentProgram.getMemory();

        // 1. IOCTL descriptor table with names
        out.println("===== IOCTL DESCRIPTORS (idx, v1, v2, flags, name) =====");
        Address base = toAddr("0x1800430d0");
        for (int i = 0; i < 113; i++) {
            Address ea = base.add(i * 24);
            int v1 = mem.getInt(ea);
            int v2 = mem.getInt(ea.add(4));
            long namePtr = mem.getLong(ea.add(8));
            int flags = mem.getInt(ea.add(16));
            String name = "";
            Address na = toAddr(namePtr);
            if (namePtr != 0 && na != null) name = readCStr(na, 64);
            out.println(String.format("[%02d] v1=0x%08X v2=0x%08X flags=0x%08X name=\"%s\" (nameptr=0x%X)",
                i, v1, v2, flags, name, namePtr));
        }

        // 2. map each VmsIfIoExecuteEx caller -> IOCTL codes
        out.println("\n===== EXPORT -> IOCTL CODES =====");
        List<Symbol> exeSyms = new ArrayList<>();
        currentProgram.getSymbolTable().getSymbols("VmsIfIoExecuteEx").forEachRemaining(exeSyms::add);
        for (Symbol s : exeSyms) {
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
            TreeSet<Address> callers = new TreeSet<>();
            while (ri.hasNext()) {
                Reference r = ri.next();
                Function caller = fm.getFunctionContaining(r.getFromAddress());
                if (caller != null) callers.add(caller.getEntryPoint());
            }
            for (Address ca : callers) {
                Function f = fm.getFunctionAt(ca);
                List<String> codes = ioctlCodesIn(f);
                out.println("IOCTLUSE " + ca + " " + f.getName() + " -> " + String.join(",", codes));
            }
        }
        // enumerator family callers
        for (String helper : new String[]{"VmsIfIoEnumeratorPrepareEx", "VmsIfIoEnumeratorPrepareEx2"}) {
            List<Symbol> hs = new ArrayList<>();
            currentProgram.getSymbolTable().getSymbols(helper).forEachRemaining(hs::add);
            for (Symbol s : hs) {
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
                TreeSet<Address> callers = new TreeSet<>();
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = fm.getFunctionContaining(r.getFromAddress());
                    if (caller != null) callers.add(caller.getEntryPoint());
                }
                out.println("\n-- callers of " + helper + " --");
                for (Address ca : callers) {
                    Function f = fm.getFunctionAt(ca);
                    List<String> codes = ioctlCodesIn(f);
                    out.println("ENUMUSE " + ca + " " + f.getName() + " -> " + String.join(",", codes));
                }
            }
        }
        // remaining direct-ioctl exports not in above (caps etc.)
        for (String n : new String[]{"VmsIfCapsQueryCapabilities", "VmsIfDriverOpenRaw", "VmsIfDriverOpen",
                                     "VmsIfDriverOpenWithFileName", "VmsIfInitializeEventServer",
                                     "VmsIfCapsInitializeLibrary", "VmsIfNicSendStatus", "VmsIfNicSendStatusEx"}) {
            List<Symbol> ss = new ArrayList<>();
            currentProgram.getSymbolTable().getSymbols(n).forEachRemaining(ss::add);
            for (Symbol s : ss) {
                Function f = fm.getFunctionAt(s.getAddress());
                if (f == null) continue;
                List<String> codes = ioctlCodesIn(f);
                out.println("DIRECT " + s.getAddress() + " " + f.getName() + " -> " + String.join(",", codes));
            }
        }

        // 3. ATL object map -> CLSID
        out.println("\n===== ATL OBJECT MAP / CLSID =====");
        List<Symbol> atlSyms = new ArrayList<>();
        currentProgram.getSymbolTable().getSymbols("_AtlComModule").forEachRemaining(atlSyms::add);
        for (Symbol s : atlSyms) out.println("ATLMOD " + s.getName() + " @ " + s.getAddress());
        Symbol atlModule = null;
        for (Symbol s : atlSyms) if (s.getAddress().getOffset() > 0x180000000L) atlModule = s;
        if (atlModule != null) {
            Address am = atlModule.getAddress();
            for (int w = 0; w < 4; w++) {
                long objMapPtr = mem.getLong(am.add(w * 8));
                if (objMapPtr > 0x180000000L && objMapPtr < 0x180100000L) {
                    out.println("ObjMapPtr candidate @ +" + (w*8) + " = 0x" + Long.toHexString(objMapPtr));
                    // dump up to 4 entries of _ATL_OBJMAP_ENTRY (each 0x28/40 bytes: pclsid, pfnUpdateRegistry, pfnCreateInstance, pfnGetObjectDescription, pfnGetCategoryMap, dwFlags?)
                    for (int e = 0; e < 4; e++) {
                        Address ent = toAddr(objMapPtr).add(e * 40);
                        long pclsid = mem.getLong(ent);
                        if (pclsid == 0) { out.println("  entry " + e + ": NULL (end)"); break; }
                        out.println("  entry " + e + ": pclsid=0x" + Long.toHexString(pclsid));
                        if (pclsid > 0x180000000L && pclsid < 0x180100000L) {
                            byte[] g = new byte[16];
                            mem.getBytes(toAddr(pclsid), g);
                            long d1 = ((g[0]&0xffL)<<24)|((g[1]&0xffL)<<16)|((g[2]&0xffL)<<8)|(g[3]&0xffL);
                            int d2 = ((g[4]&0xff)<<8)|(g[5]&0xff);
                            int d3 = ((g[6]&0xff)<<8)|(g[7]&0xff);
                            StringBuilder sb = new StringBuilder(String.format("{%08X-%04X-%04X-", d1, d2, d3));
                            for (int i = 8; i < 10; i++) sb.append(String.format("%02X", g[i]&0xff));
                            sb.append("-");
                            for (int i = 10; i < 16; i++) sb.append(String.format("%02X", g[i]&0xff));
                            sb.append("}");
                            out.println("     CLSID=" + sb);
                        }
                    }
                    break;
                }
            }
        }

        // 4. name table @18003fcc8 raw dump + xrefs
        out.println("\n===== NAME TABLE @ 0x18003fcc8 (81 entries, raw) =====");
        ReferenceIterator xr = currentProgram.getReferenceManager().getReferencesTo(toAddr("0x18003fcc8"));
        while (xr.hasNext()) {
            Reference r = xr.next();
            Function caller = fm.getFunctionContaining(r.getFromAddress());
            out.println("XREF_TO_TABLE from " + r.getFromAddress() + " in " + (caller != null ? caller.getName() : "?"));
        }
        for (int i = 0; i < 81; i++) {
            Address ea = toAddr("0x18003fcc8").add(i * 8);
            long q = mem.getLong(ea);
            String s = "";
            if (q > 0x180000000L && q < 0x180100000L) s = readCStr(toAddr(q), 64);
            out.println(String.format("NT[%02d] @%s ptr=0x%X str=\"%s\"", i, ea, q, s));
        }

        // 5. xrefs into Connect / ConnectCallback / VmsIfNotify chain heads
        out.println("\n===== EVENT SERVER TRIGGER XREFS =====");
        for (String n : new String[]{"VmsIfNotifySwitchCreated", "VmsManagementEventsServer::FireEventSourceShutdown"}) {
            List<Symbol> ss = new ArrayList<>();
            currentProgram.getSymbolTable().getSymbols(n).forEachRemaining(ss::add);
            for (Symbol s : ss) {
                out.println("SYM " + n + " @ " + s.getAddress());
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
                int cnt = 0;
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = fm.getFunctionContaining(r.getFromAddress());
                    if (cnt < 8) out.println("   <- " + (caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?") + " (at " + r.getFromAddress() + ")");
                    cnt++;
                }
                out.println("   total xrefs=" + cnt);
            }
        }

        di.dispose();
        out.close();
        println("WROTE: " + outPath);
    }
}
