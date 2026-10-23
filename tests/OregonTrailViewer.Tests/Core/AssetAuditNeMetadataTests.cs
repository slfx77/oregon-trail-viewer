// SPDX-License-Identifier: 0BSD
using System.Buffers.Binary;
using System.Globalization;
using Xunit;
using AuditProgram = OregonTrailViewer.AssetAudit.Program;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks actual NE audit CSVs and processing failures with tiny original inputs.</summary>
public sealed class AssetAuditNeMetadataTests : IDisposable
{
    private readonly string _parent = Path.GetFullPath("TestOutput");
    private readonly string _root;

    /// <summary>Creates only this test's distinct synthetic input and output directory.</summary>
    public AssetAuditNeMetadataTests()
    {
        _root = Path.Combine(_parent, nameof(AssetAuditNeMetadataTests) + "-" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(_root);
    }

    /// <summary>Verifies the absolute owned path before removing this test's temporary fixture tree.</summary>
    public void Dispose()
    {
        var resolved = Path.GetFullPath(_root);
        Assert.StartsWith(_parent + Path.DirectorySeparatorChar, resolved, StringComparison.OrdinalIgnoreCase);
        Directory.Delete(resolved, recursive: true);
    }

    /// <summary>Preserves duplicate resource rows, literal locations and the existing segment CSV schema.</summary>
    [Fact]
    public void ActualAuditKeepsResourceLocationsAndSegmentFields()
    {
        var image = new byte[0x4050];
        NeMetadataFixture.Headers().CopyTo(image, 0);
        // Keep every identity numeric so this fixture does not exercise the separate unsupported named-export route.
        BinaryPrimitives.WriteUInt16LittleEndian(image.AsSpan(0xA8), 0x8008);
        BinaryPrimitives.WriteUInt16LittleEndian(image.AsSpan(0xAE), 0x9234);

        var (exit, output, error) = Run(image);

        Assert.Equal(0, exit);
        Assert.Empty(error);
        Assert.Contains("Wrote audit output to ", output, StringComparison.Ordinal);
        var rows = File.ReadAllLines(Output("resources_sample_ne.csv"));
        Assert.Equal("binary,format,type_id,type_name,name_id,name,language_id,class,rva,raw_offset,size_bytes,manifest_status", rows[0]);
        Assert.Equal(5, rows.Length);
        string[] locations = ["0x00001000", "0x00002000", "0x00003000", "0x00004000"];
        string[] sizes = ["32", "48", "64", "80"];
        string[] names = ["0x0007", "0x0007", "0x0008", "0x0009"];
        for (var i = 0; i < 4; i++)
        {
            var columns = rows[i + 1].Split(',');
            Assert.Equal(12, columns.Length);
            Assert.Equal("sample.ne", columns[0]);
            Assert.Equal("Ne", columns[1]);
            Assert.Equal(names[i], columns[4]);
            Assert.Equal(string.Empty, columns[6]);
            Assert.Equal("0x00000000", columns[8]);
            Assert.Equal(locations[i], columns[9]);
            Assert.Equal(sizes[i], columns[10]);
        }
        var sections = File.ReadAllLines(Output("binary_sections.csv"));
        Assert.Equal("binary,format,range_kind,name,class,rva_start,rva_end,raw_start,raw_end,size_bytes,notes", sections[0]);
        Assert.Equal(3, sections.Length);
        Assert.Equal("sample.ne,Ne,segment,segment_001,code,0x00000000,0x00000000,0x00000500,0x000104FF,65536,\"flags=0x0000, align_shift=8\"", sections[1]);
        Assert.Equal("sample.ne,Ne,segment,segment_002,data,0x00000000,0x00000000,0x00123400,0x00123412,19,\"flags=0x0001, align_shift=8\"", sections[2]);
        Assert.Equal(image, File.ReadAllBytes(Path.Combine(_root, "sample.ne")));
    }

    /// <summary>The absence of a resource table cannot publish fake rows taken from unrelated NE header words.</summary>
    [Fact]
    public void AbsentResourceTableKeepsResourceCsvEmpty()
    {
        var image = NeMetadataFixture.Headers();
        BinaryPrimitives.WriteUInt16LittleEndian(image.AsSpan(0x64), 0);
        BinaryPrimitives.WriteUInt16LittleEndian(image.AsSpan(0x42), 0x800A);
        BinaryPrimitives.WriteUInt16LittleEndian(image.AsSpan(0x44), 1);

        var (exit, _, error) = Run(image);

        Assert.Equal(0, exit);
        Assert.Empty(error);
        Assert.Single(File.ReadAllLines(Output("resources_sample_ne.csv")));
        Assert.Equal(3, File.ReadAllLines(Output("binary_sections.csv")).Length);
    }

    /// <summary>A truncated NE header returns the existing processing-error exit rather than synthetic metadata.</summary>
    [Fact]
    public void TruncatedNeHeaderReturnsProcessingFailureWithoutResourceRows()
    {
        var image = NeMetadataFixture.Headers()[..0x7F];

        var (exit, output, error) = Run(image);

        Assert.Equal(1, exit);
        Assert.Empty(output);
        Assert.Contains("otassetaudit failed:", error, StringComparison.Ordinal);
        Assert.False(File.Exists(Output("resources_sample_ne.csv")));
        Assert.Equal(image, File.ReadAllBytes(Path.Combine(_root, "sample.ne")));
    }

    /// <summary>Runs the production CLI against one independently authored original and captured diagnostics.</summary>
    /// <param name="image">The small original executable fixture, never loaded as code.</param>
    /// <returns>The unchanged CLI exit convention and diagnostic streams.</returns>
    private (int Exit, string Output, string Error) Run(byte[] image)
    {
        var input = Path.Combine(_root, "sample.ne");
        File.WriteAllBytes(input, image);
        using var output = new StringWriter(CultureInfo.InvariantCulture);
        using var error = new StringWriter(CultureInfo.InvariantCulture);
        var exit = AuditProgram.Run(["--binary", input, "--output", Output(string.Empty)], output, error);
        return (exit, output.ToString(), error.ToString());
    }

    /// <summary>Resolves an output beneath this case's private audit directory.</summary>
    /// <param name="name">The existing audit output basename.</param>
    /// <returns>The complete private output path.</returns>
    private string Output(string name) => Path.Combine(_root, "output", name);
}
