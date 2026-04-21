using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class MidiHeaderTests : IDisposable
{
    private readonly string _dir;

    public MidiHeaderTests()
    {
        _dir = Path.Combine(Path.GetTempPath(), "OtvMid_" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(_dir);
    }

    public void Dispose()
    {
        if (Directory.Exists(_dir)) Directory.Delete(_dir, recursive: true);
    }

    [Fact]
    public void TryRead_ReturnsFormatTracksAndDivision()
    {
        var path = HeaderFixtures.WriteMidi(_dir, "song.mid", format: 1, tracks: 3, division: 480);

        var header = MidiHeader.TryRead(path);

        Assert.NotNull(header);
        Assert.Equal(1, header.Value.Format);
        Assert.Equal(3, header.Value.TrackCount);
        Assert.Equal(480, header.Value.Division);
    }

    [Fact]
    public void TryRead_ReturnsNullOnBadMagic()
    {
        var path = Path.Combine(_dir, "fake.mid");
        File.WriteAllBytes(path, [0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D]);

        var header = MidiHeader.TryRead(path);

        Assert.Null(header);
    }

    [Fact]
    public void TryRead_ReturnsNullOnTruncated()
    {
        var path = Path.Combine(_dir, "trunc.mid");
        File.WriteAllBytes(path, [(byte)'M', (byte)'T', (byte)'h', (byte)'d']);

        var header = MidiHeader.TryRead(path);

        Assert.Null(header);
    }
}
