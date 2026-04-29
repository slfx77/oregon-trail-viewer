// OtwinDumpResourceReferences.java
//
// Scans the current Ghidra program for direct code/data evidence that a
// resource id or named resource is referenced. This is a triage script: a
// no-code-reference result is evidence for manual review, not proof that a
// resource is unreachable through computed ids, descriptor tables, or name
// composition.
//
// Usage:
//   analyzeHeadless <projectDir> <projectName> -process <binary> -noanalysis \
//     -postScript OtwinDumpResourceReferences.java <outputCsv> \
//       [--decompile-dir <dir>] [--include-small-scalars] <resourceIdOrName> [...]
//
// Examples:
//   -postScript OtwinDumpResourceReferences.java out.csv 0x4B5E 0x4F05 BMP_SNAKE_RIVERSNOW
//   -postScript OtwinDumpResourceReferences.java out.csv --decompile-dir decomp 0x3C68
//
// @category OTWIN

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.decompiler.DecompiledFunction;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.lang.OperandType;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.Set;

public class OtwinDumpResourceReferences extends GhidraScript {

    private static final class Query {
        final String text;
        final boolean numeric;
        final long value;
        int instructionHits;
        int stringDataHits;
        int stringReferenceHits;

        Query(String text, boolean numeric, long value) {
            this.text = text;
            this.numeric = numeric;
            this.value = value;
        }

        String kind() {
            return numeric ? "numeric_id" : "resource_name";
        }
    }

    private static final class FunctionRecord {
        final Function function;
        final Set<Query> queries = new LinkedHashSet<>();

        FunctionRecord(Function function) {
            this.function = function;
        }
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            printerr("Usage: OtwinDumpResourceReferences.java <outputCsv> [--decompile-dir <dir>] <resourceIdOrName> [...]");
            return;
        }

        String outputPath = stripQuotes(args[0]);
        String decompileDir = null;
        boolean includeSmallScalars = false;
        List<Query> queries = new ArrayList<>();

        for (int i = 1; i < args.length; i++) {
            String arg = stripQuotes(args[i]);
            if ("--decompile-dir".equalsIgnoreCase(arg)) {
                if (i + 1 >= args.length) {
                    printerr("--decompile-dir requires a directory argument.");
                    return;
                }
                decompileDir = stripQuotes(args[++i]);
                continue;
            }
            if ("--include-small-scalars".equalsIgnoreCase(arg)) {
                includeSmallScalars = true;
                continue;
            }

            Query query = parseQuery(arg);
            if (query != null) {
                queries.add(query);
            }
        }

        if (queries.isEmpty()) {
            printerr("No resource ids or names supplied.");
            return;
        }

        File outputFile = ensureParent(outputPath);
        FunctionManager functionManager = currentProgram.getFunctionManager();
        ReferenceManager referenceManager = currentProgram.getReferenceManager();
        Map<String, FunctionRecord> functionsToDecompile = new LinkedHashMap<>();

        try (PrintWriter writer = new PrintWriter(new FileWriter(outputFile))) {
            writer.println("program,query,query_kind,match_kind,function,function_entry,address,block,details,decompile_file");

            scanInstructionScalars(writer, queries, includeSmallScalars, functionManager, functionsToDecompile);
            scanResourceNameStrings(writer, queries, functionManager, referenceManager, functionsToDecompile);

            if (decompileDir != null) {
                writeDecompilations(writer, decompileDir, functionsToDecompile);
            }

            for (Query query : queries) {
                if (query.instructionHits == 0 && query.stringReferenceHits == 0) {
                    String matchKind = query.stringDataHits == 0
                        ? "summary_no_match"
                        : "summary_no_code_reference";
                    String detail = "instruction_hits=0;string_data_hits=" + query.stringDataHits +
                        ";string_reference_hits=0";
                    if (!includeSmallScalars && query.numeric && query.value < 0x100) {
                        detail += ";instruction_scalar_scan=skipped_low_numeric_id";
                    }

                    writeRow(writer, query, matchKind, null, null, null, detail,
                        "");
                }
            }
        }

        println("Wrote resource-reference scan for " + queries.size() + " query item(s) to " + outputPath);
    }

    private void scanInstructionScalars(PrintWriter writer,
                                        List<Query> queries,
                                        boolean includeSmallScalars,
                                        FunctionManager functionManager,
                                        Map<String, FunctionRecord> functionsToDecompile) {
        Listing listing = currentProgram.getListing();
        InstructionIterator instructions = listing.getInstructions(true);

        while (instructions.hasNext() && !monitor.isCancelled()) {
            Instruction instruction = instructions.next();
            for (int operandIndex = 0; operandIndex < instruction.getNumOperands(); operandIndex++) {
                int operandType = instruction.getOperandType(operandIndex);
                if ((operandType & OperandType.SCALAR) == 0) {
                    continue;
                }

                Scalar scalar = instruction.getScalar(operandIndex);
                if (scalar == null) {
                    continue;
                }

                long value = scalar.getUnsignedValue();
                for (Query query : queries) {
                    if (!query.numeric || query.value != value) {
                        continue;
                    }
                    if (!includeSmallScalars && query.value < 0x100) {
                        continue;
                    }

                    query.instructionHits++;
                    Function function = functionManager.getFunctionContaining(instruction.getAddress());
                    if (function != null) {
                        remember(functionsToDecompile, function, query);
                    }

                    writeRow(writer, query, "instruction_scalar_exact", function,
                        instruction.getAddress(), blockName(instruction.getAddress()),
                        instruction.toString(), "");
                }
            }
        }
    }

    private void scanResourceNameStrings(PrintWriter writer,
                                         List<Query> queries,
                                         FunctionManager functionManager,
                                         ReferenceManager referenceManager,
                                         Map<String, FunctionRecord> functionsToDecompile) throws Exception {
        List<Query> names = new ArrayList<>();
        for (Query query : queries) {
            if (!query.numeric) {
                names.add(query);
            }
        }
        if (names.isEmpty()) {
            return;
        }

        Memory memory = currentProgram.getMemory();
        for (MemoryBlock block : memory.getBlocks()) {
            if (!block.isInitialized()) {
                continue;
            }

            long blockSize = block.getSize();
            if (blockSize <= 0 || blockSize > Integer.MAX_VALUE) {
                continue;
            }

            byte[] bytes = new byte[(int)blockSize];
            try {
                memory.getBytes(block.getStart(), bytes);
            }
            catch (Exception ex) {
                continue;
            }

            for (Query query : names) {
                findStringHits(writer, bytes, block, query, false, functionManager, referenceManager, functionsToDecompile);
                findStringHits(writer, bytes, block, query, true, functionManager, referenceManager, functionsToDecompile);
            }
        }
    }

    private void findStringHits(PrintWriter writer,
                                byte[] haystack,
                                MemoryBlock block,
                                Query query,
                                boolean utf16,
                                FunctionManager functionManager,
                                ReferenceManager referenceManager,
                                Map<String, FunctionRecord> functionsToDecompile) {
        byte[] needle = utf16 ? utf16Le(query.text) : query.text.getBytes(StandardCharsets.US_ASCII);
        if (needle.length == 0 || haystack.length < needle.length) {
            return;
        }

        for (int i = 0; i <= haystack.length - needle.length; i++) {
            if (!matchesAt(haystack, needle, i)) {
                continue;
            }

            Address hitAddress = block.getStart().add(i);
            query.stringDataHits++;
            String kind = utf16 ? "string_data_utf16le" : "string_data_ascii";
            writeRow(writer, query, kind, null, hitAddress, block.getName(), "", "");

            for (Reference reference : referenceManager.getReferencesTo(hitAddress)) {
                Address from = reference.getFromAddress();
                Function function = functionManager.getFunctionContaining(from);
                if (function != null) {
                    remember(functionsToDecompile, function, query);
                }

                query.stringReferenceHits++;
                writeRow(writer, query, "string_address_reference", function,
                    from, blockName(from), reference.getReferenceType().toString(), "");
            }
        }
    }

    private void writeDecompilations(PrintWriter writer,
                                     String decompileDir,
                                     Map<String, FunctionRecord> functionsToDecompile) throws Exception {
        if (functionsToDecompile.isEmpty()) {
            return;
        }

        File dir = new File(decompileDir);
        if (!dir.exists() && !dir.mkdirs()) {
            throw new Exception("Failed to create decompile directory: " + decompileDir);
        }

        List<FunctionRecord> records = new ArrayList<>(functionsToDecompile.values());
        records.sort(Comparator.comparing(record -> record.function.getEntryPoint().toString()));

        DecompInterface decompiler = new DecompInterface();
        decompiler.openProgram(currentProgram);
        try {
            for (FunctionRecord record : records) {
                if (monitor.isCancelled()) {
                    return;
                }

                Function function = record.function;
                String fileName = safeName(currentProgram.getName() + "_" +
                    function.getEntryPoint().toString() + "_" + function.getName()) + ".c";
                File output = new File(dir, fileName);
                String message = "";

                DecompileResults result = decompiler.decompileFunction(function, 180, monitor);
                DecompiledFunction decompiled = result == null ? null : result.getDecompiledFunction();
                if (decompiled == null) {
                    message = result == null ? "null decompiler result" : result.getErrorMessage();
                }
                else {
                    try (PrintWriter out = new PrintWriter(new FileWriter(output))) {
                        out.println("// Program: " + currentProgram.getName());
                        out.println("// Function: " + function.getName(true) + " @ " + function.getEntryPoint());
                        out.println();
                        out.println(decompiled.getC());
                    }
                    message = "decompiled";
                }

                for (Query query : record.queries) {
                    writeRow(writer, query, "decompiled_matched_function", function,
                        function.getEntryPoint(), blockName(function.getEntryPoint()),
                        message, decompiled == null ? "" : output.getPath());
                }
            }
        }
        finally {
            decompiler.dispose();
        }
    }

    private void remember(Map<String, FunctionRecord> functionsToDecompile,
                          Function function,
                          Query query) {
        String key = function.getEntryPoint().toString();
        FunctionRecord record = functionsToDecompile.get(key);
        if (record == null) {
            record = new FunctionRecord(function);
            functionsToDecompile.put(key, record);
        }
        record.queries.add(query);
    }

    private Query parseQuery(String raw) {
        String text = raw.trim();
        if (text.isEmpty()) {
            return null;
        }

        try {
            String number = text;
            int radix = 10;
            if (number.startsWith("0x") || number.startsWith("0X")) {
                number = number.substring(2);
                radix = 16;
            }

            if (number.matches("[0-9a-fA-F]+")) {
                long value = Long.parseUnsignedLong(number, radix);
                return new Query(text, true, value);
            }
        }
        catch (NumberFormatException ex) {
            // Treat it as a resource name below.
        }

        return new Query(text, false, 0);
    }

    private byte[] utf16Le(String value) {
        byte[] ascii = value.getBytes(StandardCharsets.US_ASCII);
        byte[] result = new byte[ascii.length * 2];
        for (int i = 0; i < ascii.length; i++) {
            result[i * 2] = ascii[i];
            result[i * 2 + 1] = 0;
        }
        return result;
    }

    private boolean matchesAt(byte[] haystack, byte[] needle, int offset) {
        for (int i = 0; i < needle.length; i++) {
            if (haystack[offset + i] != needle[i]) {
                return false;
            }
        }
        return true;
    }

    private String blockName(Address address) {
        if (address == null) {
            return "";
        }

        MemoryBlock block = currentProgram.getMemory().getBlock(address);
        return block == null ? "" : block.getName();
    }

    private void writeRow(PrintWriter writer,
                          Query query,
                          String matchKind,
                          Function function,
                          Address address,
                          String block,
                          String details,
                          String decompileFile) {
        writer.println(
            csv(currentProgram.getName()) + "," +
            csv(query == null ? "" : query.text) + "," +
            csv(query == null ? "" : query.kind()) + "," +
            csv(matchKind) + "," +
            csv(function == null ? "" : function.getName(true)) + "," +
            csv(function == null ? "" : function.getEntryPoint().toString()) + "," +
            csv(address == null ? "" : address.toString()) + "," +
            csv(block) + "," +
            csv(details) + "," +
            csv(decompileFile));
    }

    private String csv(String value) {
        if (value == null) {
            return "";
        }
        boolean needsQuotes = value.contains(",") || value.contains("\"") ||
            value.contains("\r") || value.contains("\n");
        String escaped = value.replace("\"", "\"\"");
        return needsQuotes ? "\"" + escaped + "\"" : escaped;
    }

    private String safeName(String value) {
        return value.replaceAll("[^A-Za-z0-9._-]+", "_");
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

    private File ensureParent(String outputPath) throws Exception {
        File outputFile = new File(outputPath);
        File parent = outputFile.getParentFile();
        if (parent != null && !parent.exists() && !parent.mkdirs()) {
            throw new Exception("Failed to create output directory: " + parent);
        }

        return outputFile;
    }
}
