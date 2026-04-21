// OtwinDumpAddressContext.java
//
// Dumps basic context for one or more addresses: symbol, containing function,
// neighboring functions, and direct references to/from the address.
//
// Usage:
//   analyzeHeadless <projectDir> <projectName> -process Oregon32.exe -noanalysis \
//     -postScript OtwinDumpAddressContext.java <output.txt> <addr1> [addr2 ...]
//
// @category OTWIN

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolTable;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;

public class OtwinDumpAddressContext extends GhidraScript {

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            printerr("Usage: OtwinDumpAddressContext.java <output.txt> <addr1> [addr2 ...]");
            return;
        }

        String outputPath = stripQuotes(args[0]);
        File outputFile = ensureParent(outputPath);

        FunctionManager functionManager = currentProgram.getFunctionManager();
        SymbolTable symbolTable = currentProgram.getSymbolTable();
        ReferenceManager referenceManager = currentProgram.getReferenceManager();

        try (PrintWriter writer = new PrintWriter(new FileWriter(outputFile))) {
            writer.println("# Address Context Report");
            writer.println("# Program: " + currentProgram.getName());
            writer.println();

            for (int i = 1; i < args.length; i++) {
                String raw = stripQuotes(args[i].trim());
                Address address = parseHexAddress(raw);

                writer.println("## " + raw);
                if (address == null) {
                    writer.println("Invalid address.");
                    writer.println();
                    continue;
                }

                writer.println("Address: " + address);

                Symbol symbol = symbolTable.getPrimarySymbol(address);
                writer.println("Primary symbol: " + (symbol == null ? "<none>" : symbol.getName(true)));

                Instruction instruction = getInstructionAt(address);
                if (instruction == null) {
                    instruction = getInstructionContaining(address);
                }
                writer.println("Instruction: " + (instruction == null ? "<none>" : instruction));

                Function atFunction = functionManager.getFunctionAt(address);
                Function containingFunction = functionManager.getFunctionContaining(address);
                Function previousFunction = findPreviousFunction(functionManager, address);
                Function nextFunction = findNextFunction(functionManager, address);

                writer.println("Function at: " + describeFunction(atFunction));
                writer.println("Function containing: " + describeFunction(containingFunction));
                writer.println("Previous function: " + describeFunction(previousFunction));
                writer.println("Next function: " + describeFunction(nextFunction));

                writer.println("References to:");
                ReferenceIterator refsTo = referenceManager.getReferencesTo(address);
                boolean hasRefsTo = false;
                while (refsTo.hasNext()) {
                    hasRefsTo = true;
                    Reference ref = refsTo.next();
                    writer.println("  " + ref.getFromAddress() + " -> " + ref.getReferenceType());
                }
                if (!hasRefsTo) {
                    writer.println("  (none)");
                }

                writer.println("References from:");
                Reference[] refsFrom = referenceManager.getReferencesFrom(address);
                if (refsFrom.length == 0) {
                    writer.println("  (none)");
                }
                else {
                    for (Reference ref : refsFrom) {
                        writer.println("  " + ref.getReferenceType() + " -> " + ref.getToAddress());
                    }
                }

                writer.println();
            }
        }

        println("Wrote address context report to " + outputPath);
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

    private Function findPreviousFunction(FunctionManager functionManager, Address address) {
        Function previous = null;
        FunctionIterator iterator = functionManager.getFunctions(true);
        while (iterator.hasNext()) {
            Function function = iterator.next();
            if (function.getEntryPoint().compareTo(address) >= 0) {
                break;
            }
            previous = function;
        }
        return previous;
    }

    private Function findNextFunction(FunctionManager functionManager, Address address) {
        FunctionIterator iterator = functionManager.getFunctions(address, true);
        while (iterator.hasNext()) {
            Function function = iterator.next();
            if (function.getEntryPoint().compareTo(address) > 0) {
                return function;
            }
        }
        return null;
    }

    private String describeFunction(Function function) {
        if (function == null) {
            return "<none>";
        }
        return function.getName(true) + " @ " + function.getEntryPoint() +
            " (" + function.getBody().getNumAddresses() + " bytes)";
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
