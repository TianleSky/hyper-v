import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Program;
import ghidra.framework.options.Options;

public class SetPdbPath extends GhidraScript {
    public void run() throws Exception {
        Options opts = currentProgram.getOptions(Program.ANALYSIS_PROPERTIES);
        String[] keys = opts.getOptionNames();
        boolean found = false;
        for (String k : keys) {
            if (k.toLowerCase().contains("pdb")) {
                println("[PDB-Option] " + k + " = " + opts.getString(k, "<non-string>"));
                found = true;
            }
        }
        if (!found) println("[PDB-Option] no pdb-related option names found");
        opts.setString("PDB Search Paths", "D:\\Tools\\AI\\Msrc\\hyper-v\\06-target-binaries-26100.34029\\winhv.sys");
        println("[SetPdbPath] PDB Search Paths set");
    }
}
