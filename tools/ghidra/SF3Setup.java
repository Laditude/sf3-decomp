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
import ghidra.program.model.data.DWordDataType;
import ghidra.program.model.data.IntegerDataType;
import ghidra.program.model.data.MutabilitySettingsDefinition;
import ghidra.program.model.data.VoidDataType;
import ghidra.program.model.data.WordDataType;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.ParameterImpl;
import ghidra.program.model.listing.ReturnParameterImpl;
import ghidra.program.model.listing.Variable;
import java.io.File;
import java.nio.file.Files;
import java.util.ArrayList;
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
                    // a block overlapping one mapped before (a battle scene's X012, 0x06070000-0x0607BAD7, and X033 at
                    // 0x06078000) is mapped from the end of the other on: until 4 Nov 2026 the exception ended the
                    // script there, so the 53 battle files got no FUNC, SIG or CONST line (X1BTL99: no function)
                    long skip = 0;
                    for (MemoryBlock o : currentProgram.getMemory().getBlocks()) {
                        if (o.contains(start)) skip = Math.max(skip, o.getEnd().subtract(start) + 1);
                    }
                    if (skip >= bytes.length) { println("SF3Setup: BLOCK " + q[1] + " inside another block, skipped"); break; }
                    if (skip > 0) {
                        println("SF3Setup: BLOCK " + q[1] + " overlaps a block mapped before: its first " + skip + " bytes left out");
                        bytes = java.util.Arrays.copyOfRange(bytes, (int) skip, bytes.length);
                        start = start.add(skip);
                    }
                    try {
                        MemoryBlock b = createMemoryBlock(q[1], start, bytes, false);
                        b.setRead(true); b.setWrite(true); b.setExecute(true);
                    } catch (Exception e) {
                        println("SF3Setup: BLOCK " + q[1] + " not mapped: " + e.getMessage());
                    }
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
                case "SIG": {                         // SIG addr name nparams v|i: a callee with that many int
                    String[] q = line.trim().split(" ");    // parameters and a void or int result (scene files'
                    Address a = toAddr(Long.parseLong(q[1], 16));   // engine calls, 2 Nov 2026)
                    disassemble(a);
                    Function f = getFunctionAt(a);
                    if (f == null) f = createFunction(a, q[2]);
                    if (f != null) {
                        f.setName(q[2], SourceType.USER_DEFINED);
                        List<Variable> ps = new ArrayList<>();
                        for (int i = 0; i < Integer.parseInt(q[3]); i++)
                            ps.add(new ParameterImpl("a" + i, IntegerDataType.dataType, currentProgram));
                        f.updateFunction(null, new ReturnParameterImpl(q[4].equals("v") ? VoidDataType.dataType
                                : IntegerDataType.dataType, currentProgram), ps,
                                Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
                        funcs++; names++;
                    }
                    break;
                }
                case "CONST": {                       // CONST addr size: a literal the code never changes, so
                    String[] q = line.trim().split(" ");    // the decompiler folds its value in
                    Address a = toAddr(Long.parseLong(q[1], 16));
                    try {
                        Data d = createData(a, q[2].equals("4") ? DWordDataType.dataType : WordDataType.dataType);
                        MutabilitySettingsDefinition.DEF.setChoice(d, MutabilitySettingsDefinition.CONSTANT);
                    } catch (Exception e) {
                        // already code or data: leave it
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
