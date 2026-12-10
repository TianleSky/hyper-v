import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Program;

public class SetPdbPath extends GhidraScript {
    public void run() throws Exception {
        String dir = "D:\\Tools\\AI\\Msrc\\hyper-v\\06-target-binaries-26100.34029\\vmsifcore.dll";
        String[] names = {
            "PDB Symbol Search Path",
            "Symbol Search Path",
            "PDB Search Path",
            "PDB Path"
        };
        for (String n : names) {
            try {
                currentProgram.getOptions(Program.ANALYSIS_PROPERTIES).setString(n, dir);
                println("[SetPdbPath] set option '" + n + "' = " + dir);
            } catch (Exception e) {
                println("[SetPdbPath] failed '" + n + "': " + e);
            }
        }
    }
}
