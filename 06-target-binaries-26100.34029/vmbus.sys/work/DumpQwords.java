import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.io.*;

public class DumpQwords extends GhidraScript {
    public void run() throws Exception {
        // args: start, end, outfile
        Address start = toAddr(getScriptArgs()[0]);
        Address end = toAddr(getScriptArgs()[1]);
        PrintWriter out = new PrintWriter(new OutputStreamWriter(
            new FileOutputStream(getScriptArgs()[2]), "UTF-8"));
        Memory mem = currentProgram.getMemory();
        FunctionManager fm = currentProgram.getFunctionManager();
        Address a = start;
        while (a.compareTo(end) < 0) {
            long v = mem.getInt(a) & 0xffffffffL;
            StringBuilder line = new StringBuilder(String.format("%s: %08x", a, v));
            if (v > 0x11100L && v < 0x40000L) {
                Function f = fm.getFunctionAt(toAddr(0x140000000L + v));
                Symbol s = currentProgram.getSymbolTable().getPrimarySymbol(toAddr(0x140000000L + v));
                if (f != null) line.append("  -> " + f.getName());
                else if (s != null) line.append("  -> " + s.getName());
                else line.append("  -> (no func at " + String.format("140%06x", v) + ")");
            }
            out.println(line);
            a = a.add(4);
        }
        out.close();
        println("done");
    }
}
