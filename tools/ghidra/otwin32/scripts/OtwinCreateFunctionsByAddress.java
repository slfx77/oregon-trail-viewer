// OtwinCreateFunctionsByAddress.java
//
// Creates functions at one or more addresses if they are currently undefined as
// functions. This is useful for callback entry points that Ghidra left as raw labels.
//
// Usage:
//   analyzeHeadless <projectDir> <projectName> -process Oregon32.exe -noanalysis \
//     -postScript OtwinCreateFunctionsByAddress.java <addr1> [addr2 ...]
//
// @category OTWIN

import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

public class OtwinCreateFunctionsByAddress extends GhidraScript {

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) {
            printerr("Usage: OtwinCreateFunctionsByAddress.java <addr1> [addr2 ...]");
            return;
        }

        for (String rawArg : args) {
            String raw = stripQuotes(rawArg.trim());
            Address address = parseHexAddress(raw);
            if (address == null) {
                printerr("Invalid address: " + raw);
                continue;
            }

            Function existing = currentProgram.getFunctionManager().getFunctionAt(address);
            if (existing != null) {
                println("Function already exists at " + address + ": " + existing.getName(true));
                continue;
            }

            disassemble(address);
            CreateFunctionCmd cmd = new CreateFunctionCmd(address);
            boolean applied = cmd.applyTo(currentProgram, monitor);
            Function created = currentProgram.getFunctionManager().getFunctionAt(address);

            if (applied && created != null) {
                println("Created function " + created.getName(true) + " @ " + created.getEntryPoint());
            }
            else {
                printerr("Failed to create function at " + address);
            }
        }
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
}
