// OtwinDumpDataWords.java
//
// Dumps consecutive 32-bit words from a starting address and resolves each
// value to a symbol or function when possible.
//
// Usage:
//   analyzeHeadless <projectDir> <projectName> -process Oregon32.exe -noanalysis \
//     -postScript OtwinDumpDataWords.java <output.txt> <addr> <count>
//
// @category OTWIN

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolTable;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;

public class OtwinDumpDataWords extends GhidraScript {

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 3) {
            printerr("Usage: OtwinDumpDataWords.java <output.txt> <addr> <count>");
            return;
        }

        String outputPath = stripQuotes(args[0]);
        Address start = parseHexAddress(stripQuotes(args[1]));
        if (start == null) {
            printerr("Invalid address: " + args[1]);
            return;
        }

        int count;
        try {
            count = Integer.parseInt(stripQuotes(args[2]));
        }
        catch (NumberFormatException ex) {
            printerr("Invalid count: " + args[2]);
            return;
        }

        File outputFile = ensureParent(outputPath);
        Memory memory = currentProgram.getMemory();
        FunctionManager functionManager = currentProgram.getFunctionManager();
        SymbolTable symbolTable = currentProgram.getSymbolTable();

        try (PrintWriter writer = new PrintWriter(new FileWriter(outputFile))) {
            writer.println("# Data Word Dump");
            writer.println("# Program: " + currentProgram.getName());
            writer.println("# Start: " + start);
            writer.println("# Count: " + count);
            writer.println();

            Address cursor = start;
            for (int i = 0; i < count; i++) {
                int rawValue = memory.getInt(cursor);
                long unsignedValue = Integer.toUnsignedLong(rawValue);
                Address target = toAddr(unsignedValue);

                writer.print(cursor);
                writer.print(" : 0x");
                writer.printf("%08x", unsignedValue);

                String description = describeTarget(functionManager, symbolTable, target);
                if (description != null) {
                    writer.print(" -> ");
                    writer.print(description);
                }
                writer.println();

                cursor = cursor.add(4);
            }
        }

        println("Wrote data word dump to " + outputPath);
    }

    private String describeTarget(FunctionManager functionManager,
                                  SymbolTable symbolTable,
                                  Address address) {
        if (address == null || !currentProgram.getMemory().contains(address)) {
            return null;
        }

        Function functionAt = functionManager.getFunctionAt(address);
        if (functionAt != null) {
            return functionAt.getName(true) + " @ " + functionAt.getEntryPoint();
        }

        Function containing = functionManager.getFunctionContaining(address);
        if (containing != null) {
            return containing.getName(true) + " +0x" +
                Long.toHexString(address.subtract(containing.getEntryPoint())) +
                " @ " + address;
        }

        Symbol symbol = symbolTable.getPrimarySymbol(address);
        if (symbol != null) {
            return symbol.getName(true) + " @ " + address;
        }

        return null;
    }

    private Address parseHexAddress(String raw) {
        String text = raw;
        if (text.startsWith("0x") || text.startsWith("0X")) {
            text = text.substring(2);
        }
        try {
            return toAddr(Long.parseUnsignedLong(text, 16));
        }
        catch (NumberFormatException ex) {
            return null;
        }
    }

    private String stripQuotes(String value) {
        if (value.length() >= 2) {
            if ((value.startsWith("\"") && value.endsWith("\"")) ||
                (value.startsWith("'") && value.endsWith("'"))) {
                return value.substring(1, value.length() - 1);
            }
        }
        return value;
    }

    private File ensureParent(String path) throws Exception {
        File file = new File(path);
        File parent = file.getParentFile();
        if (parent != null && !parent.exists() && !parent.mkdirs()) {
            throw new Exception("Failed to create output directory: " + parent);
        }
        return file;
    }
}
