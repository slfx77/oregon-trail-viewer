// OtwinDumpBlitCallSites.java
//
// For each caller of a target function, captures the immediate values pushed
// onto the stack in the window of instructions immediately preceding the call.
// Designed to recover constant arguments (width/height/resource_id) passed to
// blit / raw-bitmap loader helpers where the arguments are literals rather
// than runtime-computed. Works on both NE (segmented 16-bit Pascal) and PE
// (flat 32-bit cdecl/stdcall) programs since it reads PUSH operands directly
// from the listing.
//
// Usage:
//   analyzeHeadless <projectDir> <projectName> -process <binary> -noanalysis \
//     -postScript OtwinDumpBlitCallSites.java <outputCsv> <targetAddrOrName> [maxInstructionsBack]
//
// targetAddrOrName may be either a hex address ("0x00410490", "1088:04d8",
// "EXTERNAL:0000000e") or a function name including qualifiers
// ("KERNEL::FINDRESOURCE" or "FUN_1088_04d8").
//
// @category OTWIN

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressFactory;
import ghidra.program.model.lang.OperandType;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolTable;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Locale;
import java.util.Set;

public class OtwinDumpBlitCallSites extends GhidraScript {

    private static final int DEFAULT_WINDOW = 8;
    private static final int MAX_WINDOW = 32;

    private static final class CallRecord {
        final Function caller;
        final Address callSite;
        final List<String> pushValues;

        CallRecord(Function caller, Address callSite, List<String> pushValues) {
            this.caller = caller;
            this.callSite = callSite;
            this.pushValues = pushValues;
        }
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            printerr("Usage: OtwinDumpBlitCallSites.java <outputCsv> <targetAddrOrName> [maxInstructionsBack]");
            return;
        }

        String outputPath = stripQuotes(args[0]);
        String targetSpec = stripQuotes(args[1]);
        int window = DEFAULT_WINDOW;
        if (args.length >= 3) {
            window = Math.min(MAX_WINDOW, Math.max(1, Integer.parseInt(stripQuotes(args[2]))));
        }

        List<Address> targets = resolveTargets(targetSpec);
        if (targets.isEmpty()) {
            printerr("No targets resolved for '" + targetSpec + "'.");
            return;
        }

        FunctionManager functionManager = currentProgram.getFunctionManager();
        ReferenceManager referenceManager = currentProgram.getReferenceManager();
        Listing listing = currentProgram.getListing();
        List<CallRecord> rows = new ArrayList<>();

        for (Address target : targets) {
            for (Reference reference : referenceManager.getReferencesTo(target)) {
                if (!reference.getReferenceType().isCall()) {
                    continue;
                }

                Address callSite = reference.getFromAddress();
                Function caller = functionManager.getFunctionContaining(callSite);
                if (caller == null) {
                    continue;
                }

                List<String> pushes = collectPushImmediatesBefore(listing, callSite, window);
                rows.add(new CallRecord(caller, callSite, pushes));
            }
        }

        rows.sort(Comparator
            .comparing((CallRecord record) -> record.caller.getEntryPoint())
            .thenComparing(record -> record.callSite));

        int maxColumns = 0;
        for (CallRecord row : rows) {
            if (row.pushValues.size() > maxColumns) {
                maxColumns = row.pushValues.size();
            }
        }

        File outputFile = ensureParent(outputPath);
        try (PrintWriter writer = new PrintWriter(new FileWriter(outputFile))) {
            StringBuilder header = new StringBuilder("caller,caller_entry,call_site,push_count");
            for (int i = 0; i < maxColumns; i++) {
                header.append(",push").append(i);
            }

            writer.println(header);

            for (CallRecord row : rows) {
                StringBuilder line = new StringBuilder();
                line.append(csv(row.caller.getName(true)));
                line.append(',').append(csv(row.caller.getEntryPoint().toString()));
                line.append(',').append(csv(row.callSite.toString()));
                line.append(',').append(row.pushValues.size());
                for (int i = 0; i < maxColumns; i++) {
                    line.append(',');
                    if (i < row.pushValues.size()) {
                        line.append(csv(row.pushValues.get(i)));
                    }
                }

                writer.println(line);
            }
        }

        println("Resolved " + targets.size() + " target address(es) for '" + targetSpec + "'");
        println("Wrote " + rows.size() + " call-site rows to " + outputPath);
    }

    private List<Address> resolveTargets(String spec) {
        Set<Address> set = new LinkedHashSet<>();
        AddressFactory factory = currentProgram.getAddressFactory();

        Address direct = factory.getAddress(spec);
        if (direct != null) {
            set.add(direct);
        }

        FunctionManager functionManager = currentProgram.getFunctionManager();
        SymbolTable symbolTable = currentProgram.getSymbolTable();
        String lower = spec.toLowerCase(Locale.ROOT);

        for (Function function : functionManager.getFunctions(true)) {
            String name = function.getName(true);
            if (name.equalsIgnoreCase(spec) || name.toLowerCase(Locale.ROOT).endsWith("::" + lower)) {
                set.add(function.getEntryPoint());
            }
        }

        for (Symbol symbol : symbolTable.getAllSymbols(true)) {
            if (symbol.getAddress() == null) {
                continue;
            }

            String name = symbol.getName(true);
            if (name.equalsIgnoreCase(spec) || name.toLowerCase(Locale.ROOT).endsWith("::" + lower)) {
                set.add(symbol.getAddress());
            }
        }

        return new ArrayList<>(set);
    }

    private List<String> collectPushImmediatesBefore(Listing listing, Address callSite, int window) {
        List<String> results = new ArrayList<>();
        Instruction cursor = listing.getInstructionBefore(callSite);
        int remaining = window;
        while (cursor != null && remaining > 0) {
            String mnemonic = cursor.getMnemonicString();
            if (mnemonic != null && mnemonic.toUpperCase(Locale.ROOT).startsWith("PUSH")) {
                int operands = cursor.getNumOperands();
                for (int i = 0; i < operands; i++) {
                    int type = cursor.getOperandType(i);
                    if ((type & OperandType.SCALAR) != 0) {
                        Scalar scalar = cursor.getScalar(i);
                        if (scalar != null) {
                            results.add(formatScalar(scalar));
                            continue;
                        }
                    }

                    results.add(cursor.getDefaultOperandRepresentation(i));
                }
            } else if (mnemonic != null && mnemonic.toUpperCase(Locale.ROOT).startsWith("CALL")) {
                // Earlier call boundary — stop walking.
                break;
            }

            cursor = listing.getInstructionBefore(cursor.getAddress());
            remaining--;
        }

        Collections.reverse(results);
        return results;
    }

    private String formatScalar(Scalar scalar) {
        long value = scalar.getUnsignedValue();
        if (value < 0x10) {
            return Long.toString(value);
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
