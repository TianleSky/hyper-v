import ghidra.app.script.GhidraScript;
import ghidra.app.plugin.core.analysis.PdbUniversalAnalyzer;
import java.io.File;

public class PdbSetup extends GhidraScript {
    @Override
    public void run() throws Exception {
        File f = new File("D:\\Tools\\AI\\Msrc\\hyper-v\\06-target-binaries-26100.34029\\vmbusr.sys\\vmbusr.pdb");
        PdbUniversalAnalyzer.setPdbFileOption(currentProgram, f);
        println("[PdbSetup] PDB file option set to: " + f);
    }
}
