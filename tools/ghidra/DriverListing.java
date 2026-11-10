// Writes the whole program as a listing: one line per instruction or defined datum (address, bytes, text) and
// one line per run of undefined bytes, to <out dir>/<program>_listing.txt. Headless -postScript, one argument.
// (10 Nov 2026, for reading the 68000 sound driver's dispatch tables.)
//@category SF3

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.CodeUnitIterator;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import java.io.File;
import java.io.PrintWriter;

public class DriverListing extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        File out = new File(args[0], currentProgram.getName() + "_listing.txt");
        try (PrintWriter w = new PrintWriter(out)) {
            CodeUnitIterator it = currentProgram.getListing().getCodeUnits(true);
            long undefStart = -1, undefLen = 0;
            while (it.hasNext()) {
                CodeUnit cu = it.next();
                boolean undef = !(cu instanceof Instruction) && ((ghidra.program.model.listing.Data) cu).getDataType().getName().startsWith("undefined");
                long a = cu.getAddress().getOffset();
                if (undef) {
                    if (undefStart < 0) undefStart = a;
                    undefLen += cu.getLength();
                    continue;
                }
                if (undefStart >= 0) {
                    w.printf("%08X  .. %d undefined bytes%n", undefStart, undefLen);
                    undefStart = -1; undefLen = 0;
                }
                Function f = getFunctionAt(cu.getAddress());
                if (f != null) w.printf("%n%08X  <%s>%n", a, f.getName());
                StringBuilder hex = new StringBuilder();
                for (byte b : cu.getBytes()) hex.append(String.format("%02X", b));
                w.printf("%08X  %-20s %s%n", a, hex, cu.toString());
            }
            if (undefStart >= 0) w.printf("%08X  .. %d undefined bytes%n", undefStart, undefLen);
        }
        println("DriverListing: -> " + out);
    }
}
