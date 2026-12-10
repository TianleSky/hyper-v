import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.decompiler.*;
import java.util.*;
import java.io.*;

public class DumpEntries extends GhidraScript {
    PrintWriter out;
    void p(String s){ out.println(s); }

    String fnAt(Address a){
        Function f = currentProgram.getFunctionManager().getFunctionAt(a);
        if (f != null) return f.getName()+"@"+f.getEntryPoint();
        return "?";
    }

    void decomp(DecompInterface di, Function f){
        DecompileResults r = di.decompileFunction(f, 180, monitor);
        if (r != null && r.decompileCompleted()) p(r.getDecompiledFunction().getC());
        else p("!! decompile failed for " + f.getName() + " @ " + f.getEntryPoint());
    }

    public void run() throws Exception {
        String outPath = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmswitch.sys/work/dump_entries.txt";
        out = new PrintWriter(new BufferedWriter(new FileWriter(outPath)));

        FunctionManager fmgr = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();
        ReferenceManager rm = currentProgram.getReferenceManager();

        p("PROGRAM: " + currentProgram.getName());
        p("IMAGEBASE: " + currentProgram.getImageBase());

        int total=0, unnamed=0;
        FunctionIterator fi = fmgr.getFunctions(true);
        while (fi.hasNext()){ Function f=fi.next(); total++; if (f.getName().startsWith("FUN_")) unnamed++; }
        p("FUNCTIONS_TOTAL: " + total);
        p("FUNCTIONS_UNNAMED(FUN_): " + unnamed);

        p("\n=== EXTERNAL ENTRY POINTS ===");
        for (Address a : st.getExternalEntryPointIterator()){
            Function f = fmgr.getFunctionAt(a);
            p("EP " + a + "  " + (f==null?"?":f.getName()));
        }

        String[] targets = {
            "NdisFRegisterFilterDriver","NdisMRegisterMiniportDriver","NdisRegisterProtocolDriver",
            "NdisSetOptionalHandlers","NdisFDeregisterFilterDriver","NdisMDeregisterMiniportDriver","NdisDeregisterProtocolDriver",
            "VmbChannelAllocate","VmbChannelInitSetProcessPacketCallbacks","VmbChannelInitSetStateChangeCallbacks",
            "VmbServerChannelInitSetSaveRestorePacketCallbacks","VmbChannelEnable","VmbChannelRestoreFromBuffer",
            "VmbChannelMapGpadl","VmbChannelUnmapGpadl",
            "IoWMIRegistrationControl","WmiSystemControl","IoCreateDevice","IoCreateDeviceSecure",
            "NmrRegisterClient","NmrClientAttachProvider","NmrDeregisterClient",
            "PsCreateSystemThread","KeInitializeDpc","KeInitializeThreadedDpc",
            "ExAllocateTimer","ExSetTimer","ExQueueWorkItem",
            "NdisAllocateIoWorkItem","NdisQueueIoWorkItem","KeExpandKernelStackAndCalloutEx",
            "KeInitializeTimerEx","KeSetTimerEx",
            "MmGetSystemRoutineAddress","RtlFindExportedRoutineByName",
            "NdisMRegisterDevice","NdisRegisterDevice",
            "PoRegisterPowerSettingCallback","EtwRegister",
            "ZwDeviceIoControlFile","NdisFSetAttributes","NdisMSetMiniportAttributes",
            "NdisOpenAdapterEx","NdisOpenNDKAdapter","NdisIMAssociateMiniport",
            "ZwQuerySystemInformation","ZwQueryLicenseValue"
        };
        Set<Function> regCallers = new LinkedHashSet<>();
        p("\n=== REGISTRATION API CALL SITES ===");
        for (String t : targets){
            List<Symbol> syms = new ArrayList<>();
            st.getSymbols(t).forEachRemaining(syms::add);
            if (syms.isEmpty()){ p("MISSING: " + t); continue; }
            for (Symbol s : syms){
                ReferenceIterator ri = rm.getReferencesTo(s.getAddress());
                while (ri.hasNext()){
                    Reference r = ri.next();
                    Function caller = fmgr.getFunctionContaining(r.getFromAddress());
                    String cn = caller != null ? caller.getName()+"@"+caller.getEntryPoint() : "(no func)";
                    p("XREF " + t + " <- " + cn + " at " + r.getFromAddress());
                    if (caller != null) regCallers.add(caller);
                }
            }
        }

        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);

        Function driverEntry = null;
        for (Function f : fmgr.getFunctions(true)) {
            if (f.getName().equalsIgnoreCase("DriverEntry")) { driverEntry = f; break; }
        }
        if (driverEntry == null) {
            for (Address a : st.getExternalEntryPointIterator()){
                Function f = fmgr.getFunctionAt(a);
                if (f != null){ driverEntry = f; break; }
            }
        }
        p("\n=== DECOMP: DriverEntry @ " + (driverEntry==null?"NOT FOUND":driverEntry.getEntryPoint()) + " ===");
        if (driverEntry != null) decomp(di, driverEntry);

        for (Function f : regCallers){
            if (driverEntry != null && f.equals(driverEntry)) continue;
            p("\n=== DECOMP: " + f.getName() + " @ " + f.getEntryPoint() + " ===");
            decomp(di, f);
        }

        // generic scan: every reference from code/data to a function entry address
        p("\n=== REFS TO FUNCTION ENTRIES (from code) ===");
        InstructionIterator ii = currentProgram.getListing().getInstructions(true);
        int n=0;
        while (ii.hasNext()){
            Instruction insn = ii.next();
            for (Reference r : insn.getReferencesFrom()){
                Address to = r.getToAddress();
                Function f = fmgr.getFunctionAt(to);
                if (f != null && to.equals(f.getEntryPoint())){
                    Function container = fmgr.getFunctionContaining(insn.getAddress());
                    p("CREF " + insn.getAddress() + " in " + (container==null?"?":container.getName()+"@"+container.getEntryPoint()) + " -> " + f.getName()+"@"+f.getEntryPoint() + " [" + r.getReferenceType() + "]");
                    n++;
                }
            }
        }
        p("(total CREF lines: " + n + ")");

        p("\n=== REFS TO FUNCTION ENTRIES (from data) ===");
        DataIterator dati = currentProgram.getListing().getDefinedData(true);
        int m=0;
        while (dati.hasNext()){
            Data d = dati.next();
            for (Reference r : d.getReferencesFrom()){
                Address to = r.getToAddress();
                Function f = fmgr.getFunctionAt(to);
                if (f != null && to.equals(f.getEntryPoint())){
                    p("DREF " + d.getAddress() + " (" + d.getDataType().getName() + ") -> " + f.getName()+"@"+f.getEntryPoint() + " [" + r.getReferenceType() + "]");
                    m++;
                }
            }
        }
        p("(total DREF lines: " + m + ")");

        out.flush();
        out.close();
        di.dispose();
        println("WROTE: " + outPath);
    }
}
