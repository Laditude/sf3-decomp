// Lists every function of the current program with its body size and callers, and how much of the memory
// is instructions, to <out dir>/<program>_functions.txt. Headless -postScript with one argument: the out dir.
// (10 Nov 2026, for the 68000 sound driver's survey.)
//@category SF3

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import java.io.File;
import java.io.PrintWriter;

public class DriverList extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        File out = new File(args[0], currentProgram.getName() + "_functions.txt");
        long code = 0;
        InstructionIterator it = currentProgram.getListing().getInstructions(true);
        while (it.hasNext()) { Instruction i = it.next(); code += i.getLength(); }
        int n = 0;
        try (PrintWriter w = new PrintWriter(out)) {
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                w.printf("%08X %6d %3d callers %s%n", f.getEntryPoint().getOffset(), f.getBody().getNumAddresses(),
                         f.getCallingFunctions(monitor).size(), f.getName());
                n++;
            }
            w.printf("# %d functions, %d bytes of instructions%n", n, code);
        }
        println("DriverList: " + n + " functions, " + code + " bytes of instructions -> " + out);
    }
}
