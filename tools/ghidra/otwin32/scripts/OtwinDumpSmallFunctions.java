// OtwinDumpSmallFunctions.java
//
// Dumps functions with instruction counts at or below a configured threshold.
//
// Usage:
//   analyzeHeadless <projectDir> <projectName> -process Oregon32.exe -noanalysis \
//     -postScript OtwinDumpSmallFunctions.java <output.csv> <max-instructions> [--text-only]
//
// @category OTWIN

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSetView;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.program.model.symbol.RefType;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;

public class OtwinDumpSmallFunctions extends GhidraScript {

    private static final class FunctionRecord {
        final Function function;
        final long originalRva;
        final long contiguousSize;
        final long bodySize;
        final int instructionCount;
        final int directCallCount;
        final int callerReferenceCount;
        final String blockName;
        final String firstBytes;
        final String notes;

        FunctionRecord(Function function,
                       long originalRva,
                       long contiguousSize,
                       long bodySize,
                       int instructionCount,
                       int directCallCount,
                       int callerReferenceCount,
                       String blockName,
                       String firstBytes,
                       String notes) {
            this.function = function;
            this.originalRva = originalRva;
            this.contiguousSize = contiguousSize;
            this.bodySize = bodySize;
            this.instructionCount = instructionCount;
            this.directCallCount = directCallCount;
            this.callerReferenceCount = callerReferenceCount;
            this.blockName = blockName;
            this.firstBytes = firstBytes;
            this.notes = notes;
        }
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            printerr("Usage: OtwinDumpSmallFunctions.java <output.csv> <max-instructions> [--text-only]");
            return;
        }

        String outputPath = stripQuotes(args[0]);
        int maxInstructions = Integer.parseInt(stripQuotes(args[1]));
        boolean textOnly = false;

        for (int index = 2; index < args.length; index++) {
            if ("--text-only".equalsIgnoreCase(stripQuotes(args[index]))) {
                textOnly = true;
            }
        }

        Memory memory = currentProgram.getMemory();
        ReferenceManager referenceManager = currentProgram.getReferenceManager();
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

            int instructionCount = countInstructions(function);
            if (instructionCount > maxInstructions) {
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
                instructionCount,
                countDirectCalls(referenceManager, function),
                countCallerReferences(referenceManager, function),
                blockName,
                readFirstBytes(memory, entry, 16),
                notes));
        }

        records.sort(Comparator
            .comparingInt((FunctionRecord record) -> record.instructionCount)
            .thenComparingLong(record -> record.contiguousSize)
            .thenComparing(record -> record.function.getEntryPoint()));

        File outputFile = ensureParent(outputPath);
        try (PrintWriter writer = new PrintWriter(new FileWriter(outputFile))) {
            writer.println("name,original_va,original_rva,size,instruction_count,body_bytes,block,direct_call_count,caller_reference_count,first_bytes,notes");

            for (FunctionRecord record : records) {
                writer.println(
                    csv(record.function.getName(true)) + "," +
                    csv(formatHex(record.function.getEntryPoint().getOffset())) + "," +
                    csv(formatHex(record.originalRva)) + "," +
                    csv(formatHex(record.contiguousSize)) + "," +
                    record.instructionCount + "," +
                    record.bodySize + "," +
                    csv(record.blockName) + "," +
                    record.directCallCount + "," +
                    record.callerReferenceCount + "," +
                    csv(record.firstBytes) + "," +
                    csv(record.notes));
            }
        }

        println("Wrote small-function inventory to " + outputPath);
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

    private int countDirectCalls(ReferenceManager referenceManager, Function function) {
        int count = 0;
        InstructionIterator iterator = currentProgram.getListing().getInstructions(function.getBody(), true);
        while (iterator.hasNext()) {
            Instruction instruction = iterator.next();
            for (Reference reference : referenceManager.getReferencesFrom(instruction.getAddress())) {
                RefType type = reference.getReferenceType();
                if (type.isCall()) {
                    count++;
                }
            }
        }

        return count;
    }

    private int countCallerReferences(ReferenceManager referenceManager, Function function) {
        int count = 0;
        for (Reference ignored : referenceManager.getReferencesTo(function.getEntryPoint())) {
            count++;
        }

        return count;
    }

    private String readFirstBytes(Memory memory, Address entry, int maxBytes) {
        StringBuilder builder = new StringBuilder();
        for (int offset = 0; offset < maxBytes; offset++) {
            Address address = entry.add(offset);
            if (!memory.contains(address)) {
                break;
            }

            try {
                if (offset > 0) {
                    builder.append(' ');
                }
                builder.append(String.format("%02x", memory.getByte(address) & 0xff));
            }
            catch (Exception ex) {
                break;
            }
        }

        return builder.toString();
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
