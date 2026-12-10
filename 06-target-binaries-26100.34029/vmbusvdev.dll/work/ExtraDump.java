import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class ExtraDump extends GhidraScript {

    static final String OUT = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmbusvdev.dll/work/out/";

    public void run() throws Exception {
        FunctionManager fm = currentProgram.getFunctionManager();
        Memory mem = currentProgram.getMemory();
        AddressSpace ds = currentProgram.getAddressFactory().getDefaultAddressSpace();
        long imgBase = currentProgram.getImageBase().getOffset();

        // ---------- PART A: RTTI name per vftable ----------
        PrintWriter pw = new PrintWriter(new FileWriter(OUT + "rtti_vftables.txt"));
        List<Address> vftAddrs = new ArrayList<>();
        SymbolIterator it = currentProgram.getSymbolTable().getAllSymbols(true);
        while (it.hasNext()) {
            Symbol s = it.next();
            if (s.getName().equals("vftable") || s.getName().startsWith("vftable[") || s.getName().startsWith("vftable{")) {
                vftAddrs.add(s.getAddress());
            }
        }
        Collections.sort(vftAddrs);
        pw.println("COUNT\t" + vftAddrs.size());
        for (Address va : vftAddrs) {
            String rtti = "?";
            try {
                Address colPtrSlot = va.add(-8);
                long colPtr = mem.getLong(colPtrSlot);
                if (colPtr > imgBase && colPtr < imgBase + 0x100000) {
                    Address col = ds.getAddress(colPtr);
                    int ptdRva = mem.getInt(col.add(0xC)); // TypeDescriptor RVA
                    Address tdName = ds.getAddress(imgBase + ptdRva + 0x10);
                    StringBuilder sb = new StringBuilder();
                    for (int k = 0; k < 300; k++) {
                        byte b = mem.getByte(tdName.add(k));
                        if (b == 0) break;
                        sb.append((char)(b & 0xff));
                    }
                    rtti = sb.toString();
                }
            } catch (Exception e) { rtti = "ERR:" + e.getMessage(); }
            pw.println(va + "\t" + rtti);
        }
        pw.close();
        println("[A] rtti_vftables done");

        // ---------- PART B: compact slot dump ----------
        pw = new PrintWriter(new FileWriter(OUT + "slots_compact.txt"));
        for (Address va : vftAddrs) {
            Symbol s = currentProgram.getSymbolTable().getPrimarySymbol(va);
            pw.println("\nVFTABLE\t" + va + "\t" + (s != null ? s.getName() : "?"));
            int nonFunc = 0;
            for (int i = 0; i < 200; i++) {
                long v;
                try { v = mem.getLong(va.add(8L * i)); } catch (Exception e) { break; }
                if (v < imgBase || v >= imgBase + 0x100000) break;
                Address tgt = ds.getAddress(v);
                Function f = fm.getFunctionAt(tgt);
                if (f == null) {
                    nonFunc++;
                    pw.println("  [" + i + "]\t" + tgt + "\t?NOTFUNC");
                    if (nonFunc > 2) break;
                } else {
                    pw.println("  [" + i + "]\t" + tgt + "\t" + f.getName());
                }
            }
        }
        pw.close();
        println("[B] slots_compact done");

        // ---------- PART C: xrefs to unknown GUID 20beef08 ----------
        pw = new PrintWriter(new FileWriter(OUT + "guid20_xrefs.txt"));
        Address g20 = toAddr("1800266b0");
        ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(g20);
        while (ri.hasNext()) {
            Reference r = ri.next();
            Function caller = fm.getFunctionContaining(r.getFromAddress());
            pw.println(r.getFromAddress() + "\t" + (caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?"));
        }
        pw.close();
        println("[C] guid20 xrefs done");

        // ---------- PART D: decompile guest-path + IOCTL senders ----------
        String[] sel = {
            "180013500", // IoCompletionCallback (Vml threadpool IO)
            "180013800", // OnCompletion (VmbusVdev)
            "180011de0", // HandleCompletion
            "18001c430", // WaitCallback<lambda> (InterruptHandler)
            "18001d150", // PollWorkCallback
            "18001cf6c", // Poll
            "18001caf4", // ChannelOpened
            "18001e880", // IoCallback (VMBus::Channel)
            "18001ec40", // MapGpadl
            "18001ed20", // Open (channel)
            "18001f15c", // OpenComplete
            "18001f1e8", // SendInterrupt
            "18001e7c0", // CloseComplete
            "18001f26c", // StartWaitForAction
            "18001fe20", // RdmaIo
            "180013544", // IoControl (VmbusVdev wrapper)
            "180014690", // PowerOnCold
            "180012700", // Initialize (device open)
            "18000fdd0", // DispatchSimpleCallback
            "180010080", // FastDispatchWorkCallback
            "180016c90", // SaveReservedResources
            "180014350", // Pause
            "1800167a0", // Resume
            "180014590"  // PowerOff
        };
        DecompInterface di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        di.openProgram(currentProgram);
        pw = new PrintWriter(new FileWriter(OUT + "decomp_guestpath.txt"));
        for (String t : sel) {
            Address a = toAddr(t);
            Function f = fm.getFunctionAt(a);
            if (f == null) { pw.println("!! no func @ " + t); continue; }
            pw.println("\n//////// " + f.getName() + " @ " + a + " ////////");
            DecompileResults r = di.decompileFunction(f, 90, monitor);
            if (r != null && r.decompileCompleted())
                pw.println(r.getDecompiledFunction().getC());
            else pw.println("!! decompile failed");
        }
        // also all callers of IoControl wrapper (additional IOCTL users)
        List<Symbol> syms = new ArrayList<>();
        currentProgram.getSymbolTable().getSymbols("IoControl").forEachRemaining(syms::add);
        Set<Address> callers = new TreeSet<>();
        for (Symbol s : syms) {
            ReferenceIterator r2 = currentProgram.getReferenceManager().getReferencesTo(s.getAddress());
            while (r2.hasNext()) {
                Reference r = r2.next();
                Function caller = fm.getFunctionContaining(r.getFromAddress());
                if (caller != null) callers.add(caller.getEntryPoint());
            }
        }
        pw.println("\n==== IoControl callers (" + callers.size() + ") ====");
        int cnt = 0;
        for (Address a : callers) {
            Function f = fm.getFunctionAt(a);
            if (f == null || cnt > 40) continue;
            pw.println("\n//////// IoCtlCaller " + f.getName() + " @ " + a + " ////////");
            DecompileResults r = di.decompileFunction(f, 90, monitor);
            if (r != null && r.decompileCompleted())
                pw.println(r.getDecompiledFunction().getC());
            else pw.println("!! decompile failed");
            cnt++;
        }
        pw.close();
        di.dispose();
        println("[D] guestpath decompiles done, ioctl callers: " + cnt);
        println("DONE ExtraDump");
    }
}
