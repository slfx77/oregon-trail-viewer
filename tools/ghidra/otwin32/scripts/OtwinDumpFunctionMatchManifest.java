// OtwinDumpFunctionMatchManifest.java
//
// Writes CSV rows suitable for tools/otmatch/match-functions.ps1.
//
// Usage:
//   analyzeHeadless <projectDir> <projectName> -process Oregon32.exe -noanalysis \
//     -postScript OtwinDumpFunctionMatchManifest.java <output.csv> <addr-or-name> [...]
//
// Use --all after the output path to dump every function.
//
// @category OTWIN

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSetView;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.FunctionManager;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;

public class OtwinDumpFunctionMatchManifest extends GhidraScript {

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) {
            printerr("Usage: OtwinDumpFunctionMatchManifest.java <output.csv> [--all | <addr-or-name> ...]");
            return;
        }

        String outputPath = stripQuotes(args[0]);
        boolean dumpAll = false;
        List<String> selectors = new ArrayList<>();

        for (int index = 1; index < args.length; index++) {
            String selector = stripQuotes(args[index].trim());
            if ("--all".equalsIgnoreCase(selector)) {
                dumpAll = true;
            }
            else if (!selector.isEmpty()) {
                selectors.add(selector);
            }
        }

        FunctionManager functionManager = currentProgram.getFunctionManager();
        List<Function> functions = new ArrayList<>();

        if (dumpAll || selectors.isEmpty()) {
            FunctionIterator iterator = functionManager.getFunctions(true);
            while (iterator.hasNext()) {
                functions.add(iterator.next());
            }
        }
        else {
            Map<Address, Function> unique = new LinkedHashMap<>();
            List<String> missingSelectors = new ArrayList<>();
            for (String selector : selectors) {
                Function function = resolveFunction(functionManager, selector);
                if (function == null) {
                    missingSelectors.add(selector);
                    continue;
                }

                unique.putIfAbsent(function.getEntryPoint(), function);
            }

            if (!missingSelectors.isEmpty()) {
                throw new IllegalArgumentException("No function found for selector(s): " +
                    String.join(", ", missingSelectors));
            }

            functions.addAll(unique.values());
        }

        functions.sort(Comparator.comparing(Function::getEntryPoint));

        File outputFile = ensureParent(outputPath);
        Address imageBase = currentProgram.getImageBase();

        try (PrintWriter writer = new PrintWriter(new FileWriter(outputFile))) {
            writer.println("name,original_va,original_rva,size,candidate_va,candidate_rva,candidate_symbol,mask,notes");

            for (Function function : functions) {
                Address entry = function.getEntryPoint();
                AddressSetView body = function.getBody();
                Address maxAddress = body.getMaxAddress();
                long originalRva = entry.subtract(imageBase);
                long contiguousSize = maxAddress.subtract(entry) + 1;
                long bodySize = body.getNumAddresses();
                String notes = "";

                if (bodySize != contiguousSize) {
                    notes = "non-contiguous body_count=" + bodySize;
                }

                writer.println(
                    csv(function.getName(true)) + "," +
                    csv(formatHex(entry.getOffset())) + "," +
                    csv(formatHex(originalRva)) + "," +
                    csv(formatHex(contiguousSize)) + "," +
                    "," +
                    "," +
                    "," +
                    "," +
                    csv(notes));
            }
        }

        println("Wrote function match manifest to " + outputPath);
        println("Function rows: " + functions.size());
    }

    private Function resolveFunction(FunctionManager functionManager, String raw) {
        String text = stripQuotes(raw.trim());
        String numberText = text;
        if (numberText.startsWith("0x") || numberText.startsWith("0X")) {
            numberText = numberText.substring(2);
        }

        try {
            Address address = toAddr(Long.parseUnsignedLong(numberText, 16));
            Function function = functionManager.getFunctionAt(address);
            if (function != null) {
                return function;
            }
            return functionManager.getFunctionContaining(address);
        }
        catch (NumberFormatException ex) {
            FunctionIterator iterator = functionManager.getFunctions(true);
            while (iterator.hasNext()) {
                Function function = iterator.next();
                if (function.getName().equals(text) || function.getName(true).equals(text)) {
                    return function;
                }
            }

            return null;
        }
    }

    private String formatHex(long value) {
        if (value < 0) {
            return "-0x" + Long.toHexString(-value);
        }

        return "0x" + Long.toHexString(value);
    }

    private String csv(String value) {
        if (value == null) {
            return "";
        }

        boolean needsQuotes = value.contains(",") || value.contains("\"") ||
            value.contains("\r") || value.contains("\n");
        String escaped = value.replace("\"", "\"\"");
        if (needsQuotes) {
            return "\"" + escaped + "\"";
        }

        return escaped;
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

    private File ensureParent(String outputPath) {
        File outputFile = new File(outputPath);
        File parent = outputFile.getParentFile();
        if (parent != null && !parent.exists()) {
            parent.mkdirs();
        }

        return outputFile;
    }
}
