// OtwinDumpImportedApiCallers.java
//
// Dumps caller functions for imported Win32 API thunk functions in the current program.
//
// Usage:
//   analyzeHeadless <projectDir> <projectName> -process Oregon32.exe -noanalysis \
//     -postScript OtwinDumpImportedApiCallers.java <outputPath> CreatePalette FindResourceA ...
//
// @category OTWIN

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.symbol.ExternalLocation;
import ghidra.program.model.symbol.ExternalManager;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolTable;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.Iterator;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.Set;

public class OtwinDumpImportedApiCallers extends GhidraScript {

    private static final class TargetRecord {
        final String displayName;
        final Address address;
        final String kind;

        TargetRecord(String displayName, Address address, String kind) {
            this.displayName = displayName;
            this.address = address;
            this.kind = kind;
        }
    }

    private static final class CallerRecord {
        final Function function;
        final Address callSite;

        CallerRecord(Function function, Address callSite) {
            this.function = function;
            this.callSite = callSite;
        }
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            printerr("Usage: OtwinDumpImportedApiCallers.java <outputPath> <apiName> [apiName...]");
            return;
        }

        String outputPath = stripQuotes(args[0]);
        String[] apiNames = new String[args.length - 1];
        System.arraycopy(args, 1, apiNames, 0, apiNames.length);

        FunctionManager functionManager = currentProgram.getFunctionManager();
        ReferenceManager referenceManager = currentProgram.getReferenceManager();
        SymbolTable symbolTable = currentProgram.getSymbolTable();
        ExternalManager externalManager = currentProgram.getExternalManager();

        try (PrintWriter writer = new PrintWriter(new FileWriter(ensureParent(outputPath)))) {
            writer.println("# Imported API Caller Report");
            writer.println("# Program: " + currentProgram.getName());
            writer.println();

            for (String apiName : apiNames) {
                String normalized = apiName.trim();
                if (normalized.isEmpty()) {
                    continue;
                }

                writer.println("## " + normalized);

                List<TargetRecord> matches = findMatchingTargets(functionManager, symbolTable, externalManager, normalized);
                matches.sort(Comparator.comparing(record -> record.address));

                if (matches.isEmpty()) {
                    writer.println("No matching import thunk functions found.");
                    writer.println();
                    continue;
                }

                for (TargetRecord match : matches) {
                    writer.println(match.kind + ": " + match.displayName + " @ " + match.address);

                    List<CallerRecord> callers = collectCallers(referenceManager, functionManager, match.address);
                    callers.sort(Comparator
                        .comparing((CallerRecord record) -> record.function.getEntryPoint())
                        .thenComparing(record -> record.callSite));

                    if (callers.isEmpty()) {
                        writer.println("  No caller references found.");
                        continue;
                    }

                    for (CallerRecord caller : callers) {
                        writer.println("  " + caller.function.getName(true) +
                            " @ " + caller.function.getEntryPoint() +
                            " <- " + caller.callSite);
                    }
                }

                writer.println();
            }
        }

        println("Wrote imported API caller report to " + outputPath);
    }

    private List<TargetRecord> findMatchingTargets(FunctionManager functionManager,
                                                   SymbolTable symbolTable,
                                                   ExternalManager externalManager,
                                                   String apiName) {
        String needle = apiName.toLowerCase(Locale.ROOT);
        Map<Address, TargetRecord> matches = new LinkedHashMap<>();

        for (Function function : functionManager.getFunctions(true)) {
            String shortName = function.getName();
            String qualifiedName = function.getName(true);

            if (shortName.equalsIgnoreCase(apiName) ||
                qualifiedName.equalsIgnoreCase(apiName) ||
                qualifiedName.toLowerCase(Locale.ROOT).endsWith("::" + needle)) {
                matches.put(function.getEntryPoint(),
                    new TargetRecord(function.getName(true), function.getEntryPoint(), "Function"));
            }
        }

        for (Symbol symbol : symbolTable.getAllSymbols(true)) {
            Address address = symbol.getAddress();
            if (address == null) {
                continue;
            }

            String shortName = symbol.getName();
            String qualifiedName = symbol.getName(true);

            if (shortName.equalsIgnoreCase(apiName) ||
                qualifiedName.equalsIgnoreCase(apiName) ||
                qualifiedName.toLowerCase(Locale.ROOT).endsWith("::" + needle)) {
                matches.put(address,
                    new TargetRecord(symbol.getName(true), address, "Symbol"));
            }
        }

        for (String libraryName : externalManager.getExternalLibraryNames()) {
            Iterator<ExternalLocation> locations = externalManager.getExternalLocations(libraryName);
            while (locations.hasNext()) {
                ExternalLocation location = locations.next();
                Address address = location.getAddress();
                if (address == null) {
                    continue;
                }

                String label = location.getLabel();
                if (label == null) {
                    continue;
                }

                String lowerLabel = label.toLowerCase(Locale.ROOT);
                if (label.equalsIgnoreCase(apiName) || lowerLabel.endsWith("::" + needle)) {
                    matches.put(address,
                        new TargetRecord(libraryName + "::" + label, address, "External"));
                }
            }
        }

        return new ArrayList<>(matches.values());
    }

    private List<CallerRecord> collectCallers(ReferenceManager referenceManager,
                                              FunctionManager functionManager,
                                              Address thunkEntry) {
        Set<String> seen = new LinkedHashSet<>();
        List<CallerRecord> callers = new ArrayList<>();

        for (Reference reference : referenceManager.getReferencesTo(thunkEntry)) {
            Address fromAddress = reference.getFromAddress();
            Function caller = functionManager.getFunctionContaining(fromAddress);
            if (caller == null) {
                continue;
            }

            String key = caller.getEntryPoint().toString() + "|" + fromAddress.toString();
            if (seen.add(key)) {
                callers.add(new CallerRecord(caller, fromAddress));
            }
        }

        return callers;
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
