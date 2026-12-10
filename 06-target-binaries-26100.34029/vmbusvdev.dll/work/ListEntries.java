import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class ListEntries extends GhidraScript {

    static final String OUT = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmbusvdev.dll/work/out/";
    PrintWriter pw;

    void w(String s) throws Exception { pw.println(s); }

    public void run() throws Exception {
        new File(OUT).mkdirs();
        FunctionManager fm = currentProgram.getFunctionManager();
        Memory mem = currentProgram.getMemory();
        AddressSpace ds = currentProgram.getAddressFactory().getDefaultAddressSpace();
        long imgBase = currentProgram.getImageBase().getOffset();
        long imgMax  = imgBase + 0x100000;

        // ============ PART 1: full function inventory ============
        pw = new PrintWriter(new FileWriter(OUT + "functions.txt"));
        int n = 0;
        for (Function f : fm.getFunctions(true)) {
            w(f.getEntryPoint() + "\t" + f.getName() + "\t" + f.getBody().getNumAddresses());
            n++;
        }
        w("TOTAL\t" + n);
        pw.close();
        println("[P1] functions written: " + n);

        // ============ PART 2: vftables + slots ============
        pw = new PrintWriter(new FileWriter(OUT + "vftables.txt"));
        List<Symbol> vfts = new ArrayList<>();
        SymbolIterator it = currentProgram.getSymbolTable().getAllSymbols(true);
        while (it.hasNext()) {
            Symbol s = it.next();
            if (s.getName().contains("vftable") || s.getName().contains("`vftable")) vfts.add(s);
        }
        w("VFTABLE_COUNT\t" + vfts.size());
        for (Symbol s : vfts) {
            Address a = s.getAddress();
            w("\nVFTABLE\t" + a + "\t" + s.getName());
            for (int i = 0; i < 256; i++) {
                Address slot = a.add(8L * i);
                long v;
                try { v = mem.getLong(slot); } catch (Exception e) { break; }
                if (v == 0) { w("  slot[" + i + "]\tNULL"); continue; }
                if (v < imgBase || v >= imgMax) break;
                Address tgt = ds.getAddress(v);
                Function f = fm.getFunctionAt(tgt);
                String fname = (f != null) ? f.getName() : "?NOTFUNC";
                w("  slot[" + i + "]\t" + tgt + "\t" + fname);
            }
        }
        pw.close();
        println("[P2] vftables written: " + vfts.size());

        // ============ PART 3: IID/GUID/CLSID data symbols ============
        pw = new PrintWriter(new FileWriter(OUT + "guids.txt"));
        it = currentProgram.getSymbolTable().getAllSymbols(true);
        int g = 0;
        while (it.hasNext()) {
            Symbol s = it.next();
            String nm = s.getName();
            if (nm.contains("IID_") || nm.contains("GUID_") || nm.contains("CLSID_") || nm.contains("LIBID_")) {
                w(s.getAddress() + "\t" + nm + "\t" + s.getSymbolType());
                g++;
            }
        }
        w("GUID_SYMS\t" + g);
        pw.close();
        println("[P3] guid symbols: " + g);

        // ============ PART 4: callback-registration xrefs ============
        String[] cbImports = {
            "CreateThreadpoolIo","CreateThreadpoolWork","TrySubmitThreadpoolCallback",
            "CreateThreadpoolTimer","CreateThreadpoolWait","SetThreadpoolTimer","SetThreadpoolWait",
            "SubmitThreadpoolWork","EventRegister","SetUnhandledExceptionFilter",
            "CreateEventW","CreateEventExW","CreateSemaphoreExW","OpenSemaphoreW","DuplicateHandle",
            "DeviceIoControl","CreateFileW","NtOpenFile","RegOpenKeyExW","RegGetValueW","RegCreateKeyExW",
            "CoInitializeEx","GetModuleHandleExW","GetProcAddress"
        };
        pw = new PrintWriter(new FileWriter(OUT + "cb_xrefs.txt"));
        for (String name : cbImports) {
            List<Symbol> syms = new ArrayList<>();
            currentProgram.getSymbolTable().getSymbols(name).forEachRemaining(syms::add);
            boolean any = false;
            for (Symbol s : syms) {
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = fm.getFunctionContaining(r.getFromAddress());
                    String cn = caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?";
                    w(name + "\t<- " + cn + "\tat " + r.getFromAddress());
                    any = true;
                }
            }
            if (!any) w(name + "\t<- (no xrefs found)");
        }
        pw.close();
        println("[P4] cb xrefs written");

        // ============ PART 5: callback-ish function names ============
        pw = new PrintWriter(new FileWriter(OUT + "cb_names.txt"));
        int cbn = 0;
        for (Function f : fm.getFunctions(true)) {
            String ln = f.getName().toLowerCase();
            if (ln.contains("callback") || ln.contains("completion") || ln.contains("workitem")
                || ln.contains("timer") || ln.contains("onmessage") || ln.contains("process")
                || ln.contains("handler") || ln.contains("interrupt")) {
                w(f.getEntryPoint() + "\t" + f.getName());
                cbn++;
            }
        }
        w("CB_FUNCS\t" + cbn);
        pw.close();
        println("[P5] callback-ish funcs: " + cbn);

        // ============ PART 6: decompile selected ============
        String[] sel = {
            "180001f00", // entry (DllMain dispatch)
            "180001f50", // tls_callback_0
            "18001bfd0", // dllmain_crt_dispatch
            "18001c000", // DllGetClassObject export
            "180019d0c", // DllGetClassObject impl
            "180019e18", // DllMain impl
            "18001c014", // DllMain (2)
            "180019a80", // CreateInstance (class factory)
            "18000d96c", // VmbusVdev ctor
            "18001c440", // VMBusUserModeTransportImpl ctor
            "180013360", // InnerQueryInterface
            "18001a3d0", // InnerQueryInterface (2)
            "1800150c0", // QueryInterface
            "180015140", // QueryInterface
            "1800151c0", // QueryInterface
            "180014bd0", // PowerOnRestore
            "180016890", // Save
            "180011400", // GetVmbusHandle
            "1800114d0", // GetVmbusPipeTransport
            "18000ab54", // FromConfigurationXml
            "18000ae0c", // FromRepositoryXml
            "1800115a0"  // GetVmmsFastRestoreOnLaunch
        };
        DecompInterface di = new DecompInterface();
        DecompileOptions opts = new DecompileOptions();
        di.setOptions(opts);
        di.openProgram(currentProgram);
        PrintWriter dpw = new PrintWriter(new FileWriter(OUT + "decomp_selected.txt"));
        for (String t : sel) {
            Address a = toAddr(t);
            Function f = fm.getFunctionAt(a);
            if (f == null) { dpw.println("!! no func @ " + t); continue; }
            dpw.println("\n//////// " + f.getName() + " @ " + a + " ////////");
            DecompileResults r = di.decompileFunction(f, 60, monitor);
            if (r != null && r.decompileCompleted())
                dpw.println(r.getDecompiledFunction().getC());
            else dpw.println("!! decompile failed");
        }
        dpw.close();
        println("[P6] selected decompiles done");

        // ============ PART 7: decompile all threadpool-import callers ============
        Set<Address> callerSet = new TreeSet<>();
        String[] tpNames = {
            "CreateThreadpoolIo","CreateThreadpoolWork","TrySubmitThreadpoolCallback",
            "CreateThreadpoolTimer","CreateThreadpoolWait","SetThreadpoolTimer","SetThreadpoolWait",
            "SubmitThreadpoolWork","EventRegister","SetUnhandledExceptionFilter"
        };
        for (String name : tpNames) {
            List<Symbol> syms = new ArrayList<>();
            currentProgram.getSymbolTable().getSymbols(name).forEachRemaining(syms::add);
            for (Symbol s : syms) {
                ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
                while (ri.hasNext()) {
                    Reference r = ri.next();
                    Function caller = fm.getFunctionContaining(r.getFromAddress());
                    if (caller != null) callerSet.add(caller.getEntryPoint());
                }
            }
        }
        pw = new PrintWriter(new FileWriter(OUT + "decomp_callback_registrants.txt"));
        pw.println("CALLER COUNT: " + callerSet.size());
        int dc = 0;
        for (Address a : callerSet) {
            Function f = fm.getFunctionAt(a);
            if (f == null || dc > 60) continue;
            pw.println("\n//////// CALLER " + f.getName() + " @ " + a + " ////////");
            DecompileResults r = di.decompileFunction(f, 60, monitor);
            if (r != null && r.decompileCompleted())
                pw.println(r.getDecompiledFunction().getC());
            else pw.println("!! decompile failed");
            dc++;
        }
        pw.close();
        di.dispose();
        println("[P7] callback-registrant decompiles: " + dc);

        println("DONE ListEntries");
    }
}
