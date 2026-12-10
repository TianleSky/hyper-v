import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolTable;

public class DumpFastIo extends GhidraScript {
    @Override
    public void run() throws Exception {
        SymbolTable st = currentProgram.getSymbolTable();
        FunctionManager fm = currentProgram.getFunctionManager();
        Memory mem = currentProgram.getMemory();
        for (Symbol s : st.getSymbols("VmbusFastIoDispatch")) {
            Address a = s.getAddress();
            println("[FASTIO] table @ " + a + " (" + s.getParentNamespace().getName() + ")");
            for (int i = 0; i < 20; i++) {
                Address slot = a.add(i * 8L);
                long v = mem.getLong(slot);
                if (v == 0) { println("  slot " + i + " (+" + (i*8) + ") = 0"); continue; }
                Function f = fm.getFunctionAt(currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(v));
                println("  slot " + i + " (+" + (i*8) + ") = 0x" + Long.toHexString(v) +
                    (f != null ? "  " + f.getName(true) : ""));
            }
        }
    }
}
