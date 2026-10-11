// Writes the decompiled C of chosen functions to text files.
// Headless: -process <program> -noanalysis -postScript ExportDecomp.java <out dir> <address list file>
// The list file has one hex address per line (others are ignored); "all" exports every function.
// Output: <out dir>/<program>/<address>_<name>.c
//@category SF3

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import java.io.File;
import java.io.PrintWriter;
import java.nio.file.Files;
import java.util.ArrayList;
import java.util.List;

public class ExportDecomp extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        File out = new File(args[0], currentProgram.getName());
        out.mkdirs();
        List<Function> todo = new ArrayList<>();
        if (args[1].equals("all")) {
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) todo.add(f);
        } else {
            for (String line : Files.readAllLines(new File(args[1]).toPath())) {
                String t = line.trim();
                if (t.isEmpty() || t.startsWith("#")) continue;
                try {
                    Address a = toAddr(Long.parseLong(t.split("[ ,\t]")[0], 16));
                    Function f = getFunctionAt(a);
                    if (f == null) f = getFunctionContaining(a);
                    if (f != null) todo.add(f);
                } catch (NumberFormatException e) { /* not an address line */ }
            }
        }
        DecompInterface d = new DecompInterface();
        d.setOptions(new DecompileOptions());
        d.openProgram(currentProgram);
        int n = 0;
        for (Function f : todo) {
            DecompileResults r = d.decompileFunction(f, 60, monitor);
            String c = r.decompileCompleted() ? r.getDecompiledFunction().getC() : "/* decompile failed: " + r.getErrorMessage() + " */\n";
            String name = String.format("%08X_%s.c", f.getEntryPoint().getOffset(), f.getName());
            try (PrintWriter w = new PrintWriter(new File(out, name))) { w.print(c); }
            n++;
        }
        d.dispose();
        println("ExportDecomp: " + n + " functions -> " + out);
    }
}
