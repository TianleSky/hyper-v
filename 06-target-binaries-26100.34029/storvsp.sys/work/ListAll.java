import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

/**
 * Full inventory dump for storvsp.sys entry-point listing:
 *  - program info + symbol status
 *  - all functions (entry, name)
 *  - exports / external entry points
 *  - imports (by library)
 *  - xrefs to all imported APIs (caller identification)
 *  - xrefs to exports (who calls them internally)
 */
public class ListAll extends GhidraScript {

    PrintWriter out;

    void log(String s) { out.println(s); }

    public void run() throws Exception {
        String outDir = "D:\\Tools\\AI\\Msrc\\hyper-v\\06-target-binaries-26100.34029\\storvsp.sys\\work";
        out = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outDir + "\\listall.txt"), "UTF-8"));

        Program p = currentProgram;
        log("===== PROGRAM INFO =====");
        log("name=" + p.getName());
        log("imageBase=" + p.getImageBase());
        log("format=" + p.getExecutableFormat());
        log("language=" + p.getLanguageID());

        FunctionManager fm = p.getFunctionManager();

        // ---- all functions ----
        log("\n===== ALL FUNCTIONS =====");
        int n = 0;
        FunctionIterator fi = fm.getFunctions(true);
        while (fi.hasNext()) {
            Function f = fi.next();
            n++;
            long sz = f.getBody().getNumAddresses();
            log(String.format("FUNC %s  %s  size=0x%x", f.getEntryPoint(), f.getName(), sz));
        }
        log("TOTAL_FUNCTIONS=" + n);

        // ---- external entry points (exports) ----
        log("\n===== EXPORTS / ENTRY POINTS =====");
        SymbolTable st = p.getSymbolTable();
        for (Address a : st.getExternalEntryPointIterator()) {
            Function f = fm.getFunctionAt(a);
            log("EXPORT " + a + "  " + (f != null ? f.getName() : "?"));
        }

        // ---- imports ----
        log("\n===== IMPORTS =====");
        ExternalManager em = p.getExternalManager();
        String[] libs = em.getExternalLibraryNames();
        for (String lib : libs) {
            ExternalLocationIterator it = em.getExternalLocations(lib);
            while (it.hasNext()) {
                ExternalLocation el = it.next();
                log("IMPORT " + lib + "  " + el.getLabel());
            }
        }

        // ---- xrefs to every external symbol (caller identification) ----
        log("\n===== XREFS TO EXTERNAL SYMBOLS =====");
        for (String lib : libs) {
            ExternalLocationIterator it = em.getExternalLocations(lib);
            while (it.hasNext()) {
                ExternalLocation el = it.next();
                String label = el.getLabel();
                boolean any = false;
                SymbolIterator sit = st.getSymbols(label);
                while (sit.hasNext()) {
                    Symbol s = sit.next();
                    ReferenceIterator ri = p.getReferenceManager().getReferencesTo(s.getAddress());
                    while (ri.hasNext()) {
                        Reference r = ri.next();
                        Function caller = fm.getFunctionContaining(r.getFromAddress());
                        String cn = caller != null ? caller.getName() + "@" + caller.getEntryPoint() : "?";
                        log("XREF " + lib + "!" + label + "  <-  " + cn + "  (at " + r.getFromAddress() + ", type=" + r.getReferenceType() + ")");
                        any = true;
                    }
                }
                if (!any) {
                    log("XREF " + lib + "!" + label + "  <-  (no refs found via symbol table)");
                }
            }
        }

        out.close();
        println("ListAll done -> work\\listall.txt");
    }
}
