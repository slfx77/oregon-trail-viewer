// OtwinDumpFunctionMetrics.java
//
// Dumps per-function instruction metrics for progress reporting.
//
// Usage:
//   analyzeHeadless <projectDir> <projectName> -process Oregon32.exe -noanalysis \
//     -postScript OtwinDumpFunctionMetrics.java <output.csv> [--text-only]
//
// @category OTWIN

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressRange;
import ghidra.program.model.address.AddressRangeIterator;
import ghidra.program.model.address.AddressSetView;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.Locale;

public class OtwinDumpFunctionMetrics extends GhidraScript {

    private static final class FunctionRecord {
        final Function function;
        final long originalRva;
        final long contiguousSize;
        final long bodySize;
        final String bodyRanges;
        final int instructionCount;
        final String blockName;
        final String notes;

        FunctionRecord(Function function,
                       long originalRva,
                       long contiguousSize,
                       long bodySize,
                       String bodyRanges,
                       int instructionCount,
                       String blockName,
                       String notes) {
            this.function = function;
            this.originalRva = originalRva;
            this.contiguousSize = contiguousSize;
            this.bodySize = bodySize;
            this.bodyRanges = bodyRanges;
            this.instructionCount = instructionCount;
            this.blockName = blockName;
            this.notes = notes;
        }
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) {
            printerr("Usage: OtwinDumpFunctionMetrics.java <output.csv> [--text-only]");
            return;
        }

        String outputPath = stripQuotes(args[0]);
        boolean textOnly = false;
        for (int index = 1; index < args.length; index++) {
            if ("--text-only".equalsIgnoreCase(stripQuotes(args[index]))) {
                textOnly = true;
            }
        }

        Memory memory = currentProgram.getMemory();
        Address imageBase = currentProgram.getImageBase();
        List<FunctionRecord> records = new ArrayList<>();

        FunctionIterator iterator = currentProgram.getFunctionManager().getFunctions(true);
        while (iterator.hasNext()) {
            Function function = iterator.next();
            Address entry = function.getEntryPoint();
            MemoryBlock block = memory.getBlock(entry);
            String blockName = block == null ? "" : block.getName();
            if (textOnly && !".text".equalsIgnoreCase(blockName)) {
                continue;
            }

            AddressSetView body = function.getBody();
            Address maxAddress = body.getMaxAddress();
            long contiguousSize = maxAddress.subtract(entry) + 1;
            long bodySize = body.getNumAddresses();
            String notes = bodySize == contiguousSize ? "" : "non-contiguous body_count=" + bodySize;

            records.add(new FunctionRecord(
                function,
                entry.subtract(imageBase),
                contiguousSize,
                bodySize,
                formatBodyRanges(body, imageBase),
                countInstructions(function),
                blockName,
                notes));
        }

        records.sort(Comparator.comparing(record -> record.function.getEntryPoint()));

        File outputFile = ensureParent(outputPath);
        try (PrintWriter writer = new PrintWriter(new FileWriter(outputFile))) {
            writer.println("program,name,original_va,original_rva,size,instruction_count,body_bytes,body_ranges,block,notes");

            for (FunctionRecord record : records) {
                writer.println(
                    csv(currentProgram.getName()) + "," +
                    csv(record.function.getName(true)) + "," +
                    csv(formatHex(record.function.getEntryPoint().getOffset())) + "," +
                    csv(formatHex(record.originalRva)) + "," +
                    csv(formatHex(record.contiguousSize)) + "," +
                    record.instructionCount + "," +
                    record.bodySize + "," +
                    csv(record.bodyRanges) + "," +
                    csv(record.blockName) + "," +
                    csv(record.notes));
            }
        }

        println("Wrote function metrics to " + outputPath);
        println("Function rows: " + records.size());
    }

    private int countInstructions(Function function) {
        int count = 0;
        InstructionIterator iterator = currentProgram.getListing().getInstructions(function.getBody(), true);
        while (iterator.hasNext()) {
            iterator.next();
            count++;
        }

        return count;
    }

    private String formatBodyRanges(AddressSetView body, Address imageBase) {
        List<String> ranges = new ArrayList<>();
        AddressRangeIterator iterator = body.getAddressRanges(true);
        while (iterator.hasNext()) {
            AddressRange range = iterator.next();
            long startRva = range.getMinAddress().subtract(imageBase);
            long endRva = range.getMaxAddress().subtract(imageBase) + 1;
            ranges.add(formatRvaHex(startRva) + "-" + formatRvaHex(endRva));
        }

        return String.join(";", ranges);
    }

    private String formatRvaHex(long value) {
        return String.format(Locale.ROOT, "0x%08x", value);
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
