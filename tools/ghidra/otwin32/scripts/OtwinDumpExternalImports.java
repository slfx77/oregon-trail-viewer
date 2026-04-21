// OtwinDumpExternalImports.java
//
// Dumps the external libraries and imported symbol labels known to the current program.
//
// Usage:
//   analyzeHeadless <projectDir> <projectName> -process Oregon32.exe -noanalysis \
//     -postScript OtwinDumpExternalImports.java <outputPath>
//
// @category OTWIN

import ghidra.app.script.GhidraScript;
import ghidra.program.model.symbol.ExternalLocation;
import ghidra.program.model.symbol.ExternalManager;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.util.Iterator;

public class OtwinDumpExternalImports extends GhidraScript {

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) {
            printerr("Usage: OtwinDumpExternalImports.java <outputPath>");
            return;
        }

        String outputPath = stripQuotes(args[0]);
        ExternalManager externalManager = currentProgram.getExternalManager();

        try (PrintWriter writer = new PrintWriter(new FileWriter(ensureParent(outputPath)))) {
            writer.println("# External Import Inventory");
            writer.println("# Program: " + currentProgram.getName());
            writer.println();

            for (String libraryName : externalManager.getExternalLibraryNames()) {
                writer.println("## " + libraryName);

                Iterator<ExternalLocation> locations = externalManager.getExternalLocations(libraryName);
                while (locations.hasNext()) {
                    ExternalLocation location = locations.next();
                    writer.println(location.getLabel() + " @ " + location.getAddress());
                }

                writer.println();
            }
        }

        println("Wrote external import inventory to " + outputPath);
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
