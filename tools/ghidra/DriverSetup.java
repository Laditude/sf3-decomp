// Sets up the 68000 sound driver (SOUND.ENV's first 0x7E00 bytes, loaded at sound RAM 0) imported as a raw
// binary: the exception vector table (0x000-0x0FF) typed as pointers, and a function at every vector target
// inside the program (the reset entry 0x1000, the bus/address error handlers, the interrupt handlers).
// Headless -preScript, no arguments (10 Nov 2026).
//@category SF3

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.DWordDataType;
import ghidra.program.model.symbol.RefType;
import ghidra.program.model.symbol.SourceType;
import java.util.TreeSet;

public class DriverSetup extends GhidraScript {
    @Override
    protected void run() throws Exception {
        long end = currentProgram.getMemory().getMaxAddress().getOffset();
        TreeSet<Long> targets = new TreeSet<>();
        for (int v = 0; v < 64; v++) {
            Address a = toAddr(v * 4);
            createData(a, new DWordDataType());
            long t = getInt(a) & 0xFFFFFFFFL;
            if (v >= 1 && t >= 0x400 && t < end && (t & 1) == 0) targets.add(t);
        }
        for (long t : targets) {
            Address a = toAddr(t);
            disassemble(a);
            if (getFunctionAt(a) == null) createFunction(a, t == 0x1000 ? "drv_reset" : String.format("drv_vec_%04X", t));
        }
        // the computed jumps the analysis doesn't follow (tools/drv68k/jumptables.py, an optional argument: lines
        // "FROM TO jump|call"): each target disassembled with a reference from its jump, a call's target a function
        int nref = 0;
        String[] args = getScriptArgs();
        if (args.length > 0 && new java.io.File(args[0]).exists()) {
            for (String line : java.nio.file.Files.readAllLines(new java.io.File(args[0]).toPath())) {
                String[] p = line.trim().split("\\s+");
                if (p.length < 3) continue;
                Address from = toAddr(Long.parseLong(p[0], 16)), to = toAddr(Long.parseLong(p[1], 16));
                boolean call = p[2].equals("call");
                currentProgram.getReferenceManager().addMemoryReference(from, to,
                    call ? RefType.COMPUTED_CALL : RefType.COMPUTED_JUMP, SourceType.USER_DEFINED, 0);
                disassemble(to);
                if (call && getFunctionAt(to) == null) createFunction(to, null);
                nref++;
            }
        }
        println("DriverSetup: " + targets.size() + " vector targets, " + nref + " table references");
    }
}
