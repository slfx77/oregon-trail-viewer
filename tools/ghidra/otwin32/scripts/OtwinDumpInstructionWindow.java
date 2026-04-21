// OtwinDumpInstructionWindow.java
//
// Dumps a small instruction window around one or more addresses.
//
// Usage:
//   analyzeHeadless <projectDir> <projectName> -process Oregon32.exe -noanalysis \
//     -postScript OtwinDumpInstructionWindow.java <output.txt> <addr1> [addr2 ...]
//
// @category OTWIN

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.Listing;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;

public class OtwinDumpInstructionWindow extends GhidraScript {

    private static final int WINDOW_BEFORE = 8;
    private static final int WINDOW_AFTER = 8;

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            printerr("Usage: OtwinDumpInstructionWindow.java <output.txt> <addr1> [addr2 ...]");
            return;
        }

        String outputPath = stripQuotes(args[0]);
        File outputFile = ensureParent(outputPath);
        Listing listing = currentProgram.getListing();

        try (PrintWriter writer = new PrintWriter(new FileWriter(outputFile))) {
            writer.println("# Instruction Window Report");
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

                Instruction center = listing.getInstructionAt(address);
                if (center == null) {
                    center = listing.getInstructionContaining(address);
                }

                if (center == null) {
                    writer.println("No instruction found.");
                    writer.println();
                    continue;
                }

                Function function = getFunctionContaining(center.getAddress());
                writer.println("Center: " + center.getAddress() + "  " + center);
                writer.println("Function: " +
                    (function == null ? "<none>" : function.getName() + " @ " + function.getEntryPoint()));
                writer.println();

                Instruction start = center;
                for (int step = 0; step < WINDOW_BEFORE; step++) {
                    Instruction previous = start.getPrevious();
                    if (previous == null) {
                        break;
                    }
                    start = previous;
                }

                Instruction current = start;
                int emitted = 0;
                while (current != null && emitted <= WINDOW_BEFORE + WINDOW_AFTER) {
                    String marker = current.getAddress().equals(center.getAddress()) ? "=>" : "  ";
                    writer.println(marker + " " + current.getAddress() + "  " + current);
                    current = current.getNext();
                    emitted++;
                }

                writer.println();
            }
        }

        println("Wrote instruction window report to " + outputPath);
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
