import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.app.decompiler.*;
import java.io.*;

public class FinalDump extends GhidraScript {
    static final String OUT = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmbusvdev.dll/work/out/";
    public void run() throws Exception {
        String[] sel = {
            "18001cc90", // IoOperation (transport impl)
            "180013630", // IoOperation (wrapper, 122B)
            "18001e898", // IoComplete (channel)
            "18001d4e8", // TryRead
            "18001d74c", // TryWrite
            "18001cc0c", // CompleteJob
            "180020264", // ReadPipe<0>
            "1800204b0", // WritePipeMessage
            "18002065c", // InitializeRingBuffer
            "180020808", // ParseRingBufferGpadl
            "18001dff8", // PkSendPacketSimple
            "18001fd2c", // ProcessRdmaPackets
            "18001fb18", // ProcessRdmaPacket
            "18001d160", // RdmaFile
            "18001f850", // OpenRdmaHandle
            "180012460", // Initialize (wrapper A)
            "1800122c0", // Initialize (wrapper B)
            "1800125b4", // Initialize (wrapper C)
            "1800120f8", // Initialize (D, uses GUID 20beef08)
            "180014400", // PerformHandleTransfer
            "180016620", // Reset
            "180017760", // Teardown
            "180010a00", // GetDependencies
            "18001a7c0", // class factory QueryInterface
            "1800115a0", // GetVmmsFastRestoreOnLaunch
            "180016690", // ResetPartition
            "1800159b0", // RdmaFile (wrapper)
            "180017760"  // Teardown dup
        };
        DecompInterface di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        di.openProgram(currentProgram);
        PrintWriter pw = new PrintWriter(new FileWriter(OUT + "decomp_final.txt"));
        for (String t : sel) {
            Address a = toAddr(t);
            Function f = currentProgram.getFunctionManager().getFunctionAt(a);
            if (f == null) { pw.println("!! no func @ " + t); continue; }
            pw.println("\n//////// " + f.getName() + " @ " + a + " ////////");
            DecompileResults r = di.decompileFunction(f, 90, monitor);
            if (r != null && r.decompileCompleted())
                pw.println(r.getDecompiledFunction().getC());
            else pw.println("!! decompile failed");
        }
        pw.close();
        di.dispose();
        println("DONE FinalDump");
    }
}
