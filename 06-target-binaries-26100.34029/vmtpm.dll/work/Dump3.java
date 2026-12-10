import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import java.io.*;

public class Dump3 extends GhidraScript {
    void dumpBytes(StringBuilder sb, long a, int n) {
        try {
            sb.append("bytes @ " + Long.toHexString(a) + ": ");
            for (int i = 0; i < n; i++) {
                sb.append(String.format("%02x ", currentProgram.getMemory().getByte(toAddr(a + i)) & 0xffL));
            }
            sb.append("\n");
        } catch (Exception e) {
            sb.append("bytes @ " + Long.toHexString(a) + ": READ FAILED " + e.getMessage() + "\n");
        }
    }
    void q(StringBuilder sb, long a) {
        try { sb.append("q @ " + Long.toHexString(a) + " = 0x" + Long.toHexString(currentProgram.getMemory().getLong(toAddr(a))) + "\n"); }
        catch (Exception e) { sb.append("q @ " + Long.toHexString(a) + " READ FAILED\n"); }
    }
    void guid(StringBuilder sb, long a, String label) {
        try {
            int d1 = Integer.reverseBytes(currentProgram.getMemory().getInt(toAddr(a)));
            short d2 = Short.reverseBytes(currentProgram.getMemory().getShort(toAddr(a + 4)));
            short d3 = Short.reverseBytes(currentProgram.getMemory().getShort(toAddr(a + 6)));
            byte[] rest = new byte[8];
            for (int i = 0; i < 8; i++) rest[i] = currentProgram.getMemory().getByte(toAddr(a + 8 + i));
            sb.append("[GUID] " + label + " @ " + Long.toHexString(a) + " = " +
                String.format("%08x-%02x%02x-%02x%02x-", d1, (d2 >> 8) & 0xff, d2 & 0xff, (d3 >> 8) & 0xff, d3 & 0xff));
            sb.append(String.format("%02x%02x-%02x%02x%02x%02x%02x%02x\n",
                rest[0] & 0xff, rest[1] & 0xff, rest[2] & 0xff, rest[3] & 0xff, rest[4] & 0xff, rest[5] & 0xff, rest[6] & 0xff, rest[7] & 0xff));
        } catch (Exception e) { sb.append("[GUID] " + label + " READ FAILED\n"); }
    }

    public void run() throws Exception {
        StringBuilder sb = new StringBuilder();
        guid(sb, 0x180024320L, "VTPM_DEVICE_ID (CLSID?)");
        dumpBytes(sb, 0x180024320L, 0x20);
        dumpBytes(sb, 0x18001fc40L, 0x40);
        dumpBytes(sb, 0x18001f5f0L, 0x48);
        dumpBytes(sb, 0x18001f780L, 0x48);
        dumpBytes(sb, 0x18001f128L, 0x60);
        dumpBytes(sb, 0x180035a40L, 0x60);
        dumpBytes(sb, 0x18001f110L, 0x20);
        q(sb, 0x18001fc40L);
        q(sb, 0x18001fc48L);
        q(sb, 0x18001fc50L);
        // scan .rdata for the RPC server interface GUID candidate region right before dispatch tables:
        dumpBytes(sb, 0x18001f830L, 0x60);
        dumpBytes(sb, 0x18001f610L, 0x20);
        dumpBytes(sb, 0x18001f7c8L, 0x30);
        String out = "D:/Tools/AI/Msrc/hyper-v/06-target-binaries-26100.34029/vmtpm.dll/work/guids.txt";
        try (PrintWriter pw = new PrintWriter(new OutputStreamWriter(new FileOutputStream(out), "UTF-8"))) { pw.print(sb); }
        println("WROTE " + out);
    }
}
