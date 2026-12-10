import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class DumpBatch5 extends GhidraScript {
    public void run() throws Exception {
        String[] names = {
            "VmsExtFilterIngressFilterNetBufferLists","VmsExtFilterEgressFilterNetBufferLists",
            "VmsExtFilterSourceProcessing","VmsExtFilterDestinationProcessing","VmsExtFilterIndicatePackets",
            "VmsExtFilterReceiveNetBufferLists","VmsExtFilterSendNetBufferLists"
        };
        SymbolTable st = currentProgram.getSymbolTable();
        FunctionManager fmgr = currentProgram.getFunctionManager();
        for (String n : names){
            List<Symbol> sl = new ArrayList<>();
            st.getSymbols(n).forEachRemaining(sl::add);
            if (sl.isEmpty()) println("RESOLVE " + n + " = NOT FOUND");
            for (Symbol s : sl) println("RESOLVE " + n + " = " + s.getAddress());
        }
    }
}
