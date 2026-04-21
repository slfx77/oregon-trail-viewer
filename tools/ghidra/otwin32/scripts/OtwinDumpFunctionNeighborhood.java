// OtwinDumpFunctionNeighborhood.java
//
// Dumps direct callers and direct call targets for one or more functions by address.
//
// Usage:
//   analyzeHeadless <projectDir> <projectName> -process Oregon32.exe -noanalysis \
//     -postScript OtwinDumpFunctionNeighborhood.java <output.txt> <addr1> [addr2 ...]
//
// @category OTWIN

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.program.model.symbol.RefType;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolTable;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

public class OtwinDumpFunctionNeighborhood extends GhidraScript {

    private static final class CallerRecord {
        final Function function;
        final Address callSite;

        CallerRecord(Function function, Address callSite) {
            this.function = function;
            this.callSite = callSite;
        }
    }

    private static final class CalleeRecord {
        final Address callSite;
        final Address targetAddress;
        final String targetName;

        CalleeRecord(Address callSite, Address targetAddress, String targetName) {
            this.callSite = callSite;
            this.targetAddress = targetAddress;
            this.targetName = targetName;
        }
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            printerr("Usage: OtwinDumpFunctionNeighborhood.java <output.txt> <addr1> [addr2 ...]");
            return;
        }

        String outputPath = stripQuotes(args[0]);
        File outputFile = ensureParent(outputPath);

        FunctionManager functionManager = currentProgram.getFunctionManager();
        ReferenceManager referenceManager = currentProgram.getReferenceManager();
        SymbolTable symbolTable = currentProgram.getSymbolTable();

        try (PrintWriter writer = new PrintWriter(new FileWriter(outputFile))) {
            writer.println("# Function Neighborhood Report");
            writer.println("# Program: " + currentProgram.getName());
            writer.println();

            for (int i = 1; i < args.length; i++) {
                Function function = resolveFunction(functionManager, args[i]);
                writer.println("## " + args[i]);

                if (function == null) {
                    writer.println("No function found.");
                    writer.println();
                    continue;
                }

                writer.println("Function: " + function.getName(true) + " @ " + function.getEntryPoint());
                writer.println("Size: " + function.getBody().getNumAddresses() + " bytes");
                writer.println();

                writer.println("Callers:");
                List<CallerRecord> callers = collectCallers(referenceManager, functionManager, function);
                callers.sort(Comparator
                    .comparing((CallerRecord record) -> record.function.getEntryPoint())
                    .thenComparing(record -> record.callSite));
                if (callers.isEmpty()) {
                    writer.println("  (none)");
                }
                else {
                    for (CallerRecord caller : callers) {
                        writer.println("  " + caller.function.getName(true) +
                            " @ " + caller.function.getEntryPoint() +
                            " <- " + caller.callSite);
                    }
                }

                writer.println();
                writer.println("Direct calls:");
                List<CalleeRecord> callees = collectCallees(referenceManager, symbolTable, functionManager, function);
                callees.sort(Comparator
                    .comparing((CalleeRecord record) -> record.targetAddress, Comparator.nullsLast(Comparator.naturalOrder()))
                    .thenComparing(record -> record.callSite));
                if (callees.isEmpty()) {
                    writer.println("  (none)");
                }
                else {
                    for (CalleeRecord callee : callees) {
                        String targetAddress = callee.targetAddress == null ? "<unknown>" : callee.targetAddress.toString();
                        writer.println("  " + callee.callSite + " -> " + callee.targetName + " @ " + targetAddress);
                    }
                }

                writer.println();
            }
        }

        println("Wrote function neighborhood report to " + outputPath);
    }

    private Function resolveFunction(FunctionManager functionManager, String raw) {
        String text = stripQuotes(raw.trim());
        if (text.startsWith("0x") || text.startsWith("0X")) {
            text = text.substring(2);
        }

        try {
            Address address = toAddr(Long.parseUnsignedLong(text, 16));
            Function function = functionManager.getFunctionAt(address);
            if (function != null) {
                return function;
            }
            return functionManager.getFunctionContaining(address);
        }
        catch (NumberFormatException ex) {
            return null;
        }
    }

    private List<CallerRecord> collectCallers(ReferenceManager referenceManager,
                                              FunctionManager functionManager,
                                              Function target) {
        Set<String> seen = new LinkedHashSet<>();
        List<CallerRecord> callers = new ArrayList<>();

        for (Reference reference : referenceManager.getReferencesTo(target.getEntryPoint())) {
            Address fromAddress = reference.getFromAddress();
            Function caller = functionManager.getFunctionContaining(fromAddress);
            if (caller == null) {
                continue;
            }

            String key = caller.getEntryPoint() + "|" + fromAddress;
            if (seen.add(key)) {
                callers.add(new CallerRecord(caller, fromAddress));
            }
        }

        return callers;
    }

    private List<CalleeRecord> collectCallees(ReferenceManager referenceManager,
                                              SymbolTable symbolTable,
                                              FunctionManager functionManager,
                                              Function function) {
        Map<String, CalleeRecord> seen = new LinkedHashMap<>();
        InstructionIterator iterator = currentProgram.getListing().getInstructions(function.getBody(), true);
        while (iterator.hasNext()) {
            Instruction instruction = iterator.next();
            for (Reference reference : referenceManager.getReferencesFrom(instruction.getAddress())) {
                RefType type = reference.getReferenceType();
                if (!type.isCall()) {
                    continue;
                }

                Address targetAddress = reference.getToAddress();
                String targetName = describeTarget(symbolTable, functionManager, targetAddress);
                String key = instruction.getAddress() + "|" + targetAddress + "|" + targetName;
                seen.putIfAbsent(key, new CalleeRecord(instruction.getAddress(), targetAddress, targetName));
            }
        }

        return new ArrayList<>(seen.values());
    }

    private String describeTarget(SymbolTable symbolTable,
                                  FunctionManager functionManager,
                                  Address address) {
        if (address == null) {
            return "<unknown>";
        }

        Function function = functionManager.getFunctionAt(address);
        if (function != null) {
            return function.getName(true);
        }

        Symbol symbol = symbolTable.getPrimarySymbol(address);
        if (symbol != null) {
            return symbol.getName(true);
        }

        return "<unnamed>";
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
