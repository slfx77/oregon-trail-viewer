// OtwinDecompileFunctionsByAddress.java
//
// Decompiles one or more functions by address from the current program.
//
// Usage:
//   analyzeHeadless <projectDir> <projectName> -process Oregon32.exe -noanalysis \
//     -postScript OtwinDecompileFunctionsByAddress.java <output.c> <addr1> [addr2 ...]
//
// @category OTWIN

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.decompiler.DecompiledFunction;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;

public class OtwinDecompileFunctionsByAddress extends GhidraScript {

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            printerr("Usage: OtwinDecompileFunctionsByAddress.java <output.c> <addr1> [addr2 ...]");
            return;
        }

        String outputPath = stripQuotes(args[0]);
        File outputFile = ensureParent(outputPath);

        FunctionManager functionManager = currentProgram.getFunctionManager();
        DecompInterface decompiler = new DecompInterface();
        decompiler.openProgram(currentProgram);

        int success = 0;
        int failed = 0;

        try (PrintWriter out = new PrintWriter(new FileWriter(outputFile))) {
            out.println("// OTWIN targeted Ghidra decompilation");
            out.println("// Program: " + currentProgram.getName());
            out.println();

            for (int i = 1; i < args.length; i++) {
                String raw = args[i].trim();
                String text = raw;
                if (text.startsWith("0x") || text.startsWith("0X")) {
                    text = text.substring(2);
                }

                long addressValue;
                try {
                    addressValue = Long.parseUnsignedLong(text, 16);
                } catch (NumberFormatException ex) {
                    out.println("// ========================================");
                    out.println("// INVALID ADDRESS ARGUMENT: " + raw);
                    out.println("// ========================================");
                    out.println();
                    failed++;
                    continue;
                }

                Address address = toAddr(addressValue);
                Function function = functionManager.getFunctionAt(address);
                if (function == null) {
                    function = functionManager.getFunctionContaining(address);
                }

                out.println("// ========================================");
                out.println("// Requested address: 0x" + Long.toHexString(addressValue));

                if (function == null) {
                    out.println("// NO FUNCTION FOUND");
                    out.println("// ========================================");
                    out.println();
                    failed++;
                    continue;
                }

                out.println("// Function: " + function.getName() + " @ " + function.getEntryPoint());
                out.println("// Size: " + function.getBody().getNumAddresses() + " bytes");
                out.println("// ========================================");

                println("Decompiling " + function.getName() + " @ " + function.getEntryPoint());
                DecompileResults result = decompiler.decompileFunction(function, 180, monitor);
                if (result == null) {
                    out.println("// DECOMPILE ERROR: null result");
                    out.println();
                    failed++;
                    continue;
                }

                DecompiledFunction decompiled = result.getDecompiledFunction();
                if (decompiled == null) {
                    out.println("// DECOMPILE ERROR: " + result.getErrorMessage());
                    out.println();
                    failed++;
                    continue;
                }

                out.println(decompiled.getC());
                out.println();
                success++;
            }
        }

        decompiler.dispose();
        println("OtwinDecompileFunctionsByAddress: success=" + success + ", failed=" + failed +
            ", output=" + outputPath);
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
