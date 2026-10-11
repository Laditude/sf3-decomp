// Sets up an SF3 code module imported as a raw binary: maps resident code next to it, creates the
// function entries found by tools/sh2/disasm.py and applies the project's names.
// Run as a headless -preScript with one argument: the folder holding <program name>.setup files
// (see prepare.py). The program is moved to the BASE address the setup file gives.
//@category SF3

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;
import java.io.File;
import java.nio.file.Files;
import java.util.List;

public class SF3Setup extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        File dir = new File(args[0]);
        File setup = new File(dir, currentProgram.getName() + ".setup");
        if (!setup.exists()) { println("SF3Setup: no " + setup); return; }
        List<String> lines = Files.readAllLines(setup.toPath());
        int funcs = 0, names = 0;
        for (String line : lines) {
            String[] p = line.trim().split(" ", 3);
            if (p.length < 2) continue;
            switch (p[0]) {
                case "BASE": {                        // BASE addr: rebase the imported image
                    Address base = toAddr(Long.parseLong(p[1], 16));
                    if (!currentProgram.getImageBase().equals(base))
                        currentProgram.setImageBase(base, true);
                    break;
                }
                case "BLOCK": {                       // BLOCK name file base
                    String[] q = line.trim().split(" ");
                    byte[] bytes = Files.readAllBytes(new File(dir, q[2]).toPath());
                    Address start = toAddr(Long.parseLong(q[3], 16));
                    MemoryBlock b = createMemoryBlock(q[1], start, bytes, false);
                    b.setRead(true); b.setWrite(true); b.setExecute(true);
                    break;
                }
                case "FUNC": {                        // FUNC addr [name]
                    Address a = toAddr(Long.parseLong(p[1], 16));
                    disassemble(a);
                    Function f = getFunctionAt(a);
                    if (f == null) f = createFunction(a, null);
                    if (f != null) {
                        funcs++;
                        if (p.length > 2) { f.setName(p[2], SourceType.USER_DEFINED); names++; }
                    }
                    break;
                }
                case "LABEL": {
                    try {
                        createLabel(toAddr(Long.parseLong(p[1], 16)), p[2], true, SourceType.USER_DEFINED);
                        names++;
                    } catch (Exception e) {
                        println("label " + p[1] + " " + p[2] + ": " + e.getMessage());
                    }
                    break;
                }
                case "COMMENT": {
                    Address a = toAddr(Long.parseLong(p[1], 16));
                    if (p.length > 2 && currentProgram.getMemory().contains(a))
                        currentProgram.getListing().setComment(a, CodeUnit.PLATE_COMMENT, p[2]);
                    break;
                }
                default:
                    break;
            }
        }
        println("SF3Setup: " + funcs + " functions, " + names + " names from " + setup.getName());
    }
}
