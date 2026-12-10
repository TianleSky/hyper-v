import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;

public class VhdmpDump3 extends GhidraScript {
    DecompInterface di;

    String decomp(Function f) {
        DecompileResults r = di.decompileFunction(f, 120, monitor);
        return r != null && r.decompileCompleted() ? r.getDecompiledFunction().getC() : "!! decompile failed\n";
    }

    String resolvePtr(long v) {
        Address a = toAddr(v);
        Function f = currentProgram.getFunctionManager().getFunctionAt(a);
        if (f != null) return f.getName();
        Symbol s = currentProgram.getSymbolTable().getPrimarySymbol(a);
        if (s != null) return s.getName() + " (data)";
        return String.format("0x%016x", v);
    }

    void dumpCdbTable(String name, int baseOp) throws Exception {
        List<Symbol> syms = new ArrayList<>();
        currentProgram.getSymbolTable().getSymbols(name).forEachRemaining(syms::add);
        for (Symbol s : syms) {
            Address base = s.getAddress();
            println("[table] " + name + " @ " + base);
            Memory mem = currentProgram.getMemory();
            PrintWriter pw = new PrintWriter(new FileWriter(
                "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vhdmp.sys/work/" + name + ".txt"));
            for (int i = 0; i < 256; i++) {
                long v = mem.getLong(base.add(i * 8));
                if (v != 0) {
                    pw.println(String.format("opcode 0x%02x (dec %d): %s @ 0x%016x",
                        baseOp + i, baseOp + i, resolvePtr(v), v));
                }
            }
            pw.close();
        }
    }

    public void run() throws Exception {
        String outDir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vhdmp.sys/work/";
        di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        di.openProgram(currentProgram);

        dumpCdbTable("VhdScsiDispatchTable", 0);
        dumpCdbTable("IsoScsiDispatchTable", 0);

        String[] targets = {
            "VhdmpiExecuteScsiRequest", "VhdmpiVhdExecuteScsi", "VhdmpiIsoExecuteScsi",
            "VhdmpiScsiCommandPassthrough", "VhdmpiProcessRawScsiCommand",
            "VhdmpiProcessShutdown", "VhdmpiProcessLunReset", "VhdmpiHandlePnpSrbRequest",
            "VhdmpiStorPortEndIo", "VhdmpiCompletionTimerExpired", "VhdmpiScsiTimerFired",
            "VhdmpCreateControlObject", "VhdmpiRegisterWithRootEnumerator",
            "VhdmpiDriverUnload", "VhdmpiCreateHandler", "VhdmpiRawIoHandler",
            "VhdmpiRootControlObjectDeviceControlHandlerKernelMode",
            "VhdmpiRootControlObjectDeviceControlHandlerUserMode",
            "VhdmpiIsoControlObjectDeviceControlHandler", "VhdmpiPnpHandler",
            "VhdmpiCleanupHandler", "VhdmpiIoPerfTimerHandler", "VhdmpiCheckpointDiskWorker",
            "VhdmpNotifySystemEventDismount", "VhdmpiNonPnpRead", "VhdmpiNonPnpWrite",
            "VhdmpiNonPnpFlushBuffers", "VhdmpiHandleScsiParsingResult",
            "VhdmpiLockBackingFileThread", "VhdmpiIsoAsyncNotify"
        };
        FunctionManager fm = currentProgram.getFunctionManager();
        StringBuilder sb = new StringBuilder();
        for (String t : targets) {
            List<Symbol> syms = new ArrayList<>();
            currentProgram.getSymbolTable().getSymbols(t).forEachRemaining(syms::add);
            boolean found = false;
            for (Symbol s : syms) {
                Function f = fm.getFunctionAt(s.getAddress());
                if (f == null) continue;
                found = true;
                sb.append("\n////////// ").append(f.getName()).append(" @ ").append(f.getEntryPoint()).append(" //////////\n");
                sb.append(decomp(f));
            }
            if (!found) sb.append("\n!! NOT FOUND: ").append(t).append("\n");
        }
        try (PrintWriter pw = new PrintWriter(new FileWriter(outDir + "handlers2.c"))) { pw.print(sb); }
        println("[wrote] handlers2.c");
        di.dispose();
    }
}
