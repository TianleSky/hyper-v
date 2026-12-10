import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;

public class ProbeBytes extends GhidraScript {
    public void run() throws Exception {
        Memory mem = currentProgram.getMemory();
        Address a = toAddr("0x180010f00");
        StringBuilder hex = new StringBuilder();
        for (int i = 0; i < 0x60; i++) {
            try {
                byte b = mem.getByte(a.add(i));
                hex.append(String.format("%02x ", b));
            } catch (Exception e) { hex.append("ERR "); }
        }
        println("BYTES@180010f00: " + hex);

        String[] pats = {
            "49 00 4f 00 43 00 54 00 4c 00 5f 00",
            "49 00 4f 00",
            "49 4f 43 54 4c",
            "5c 00 5c 00 2e 00 5c 00"
        };
        for (String pat : pats) {
            Address found = findBytes(currentProgram.getMinAddress(), pat);
            println("findBytes('" + pat + "') from min -> " + found);
            found = findBytes(a.add(-0x2000), pat);
            println("findBytes('" + pat + "') near 10f00 -> " + found);
        }
        println("MemoryBlocks:");
        for (MemoryBlock b : mem.getBlocks()) {
            println("  " + b.getName() + " " + b.getStart() + "-" + b.getEnd() + " init=" + b.isInitialized());
        }
    }
}
