import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.scalar.Scalar;
import java.io.*;
import java.util.*;

public class ImmScan extends GhidraScript {
    public void run() throws Exception {
        String outDir = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/hvax64.exe/work/";
        FunctionManager fm = currentProgram.getFunctionManager();
        PrintWriter pw = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream(outDir + "imms.txt"), "UTF-8"));
        InstructionIterator it = currentProgram.getListing().getInstructions(true);
        int nMsr = 0, nHv1 = 0, nCmp = 0;
        while (it.hasNext()) {
            Instruction i = it.next();
            Function f = fm.getFunctionContaining(i.getAddress());
            String fn = f != null ? f.getName() + "@" + f.getEntryPoint() : "?";
            String s = i.toString();
            int sp = s.indexOf(' ');
            String mnem = sp < 0 ? s : s.substring(0, sp);
            for (int k = 0; k < i.getNumOperands(); k++) {
                for (Object o : i.getOpObjects(k)) {
                    if (o instanceof Scalar) {
                        long v = ((Scalar) o).getSignedValue();
                        // synthetic MSR / CPUID leaf range
                        if (v >= 0x40000000L && v <= 0x40000200L) {
                            pw.println("MSR  " + i.getAddress() + "  " + fn + "  " + i + "  imm=0x" + Long.toHexString(v));
                            nMsr++;
                        } else if (v == 0x31237648L || v == 0x40000001L || v == 0x40000005L || v == 0x40000004L) {
                            pw.println("HV1  " + i.getAddress() + "  " + fn + "  " + i + "  imm=0x" + Long.toHexString(v));
                            nHv1++;
                        } else if ((mnem.startsWith("CMP") || mnem.startsWith("TEST")) && v >= 0x40 && v <= 0x400) {
                            pw.println("CMP  " + i.getAddress() + "  " + fn + "  " + i);
                            nCmp++;
                        }
                    }
                }
            }
        }
        pw.println("TOTAL MSR-range=" + nMsr + " HV1=" + nHv1 + " CMP40-400=" + nCmp);
        pw.close();
        println("MSR=" + nMsr + " HV1=" + nHv1 + " CMP=" + nCmp);
    }
}
