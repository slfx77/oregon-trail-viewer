using System.Buffers.Binary;
using System.Text;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Supplies two identical short MIDI files and a replaceable, portable SF2 or DLS bank.</summary>
internal sealed class MidiBatchBankFixture : IDisposable
{
    private static readonly byte[] WaveFormat =
        [1, 0, 1, 0, 0x44, 0xac, 0, 0, 0x88, 0x58, 1, 0, 2, 0, 16, 0];
    private static readonly byte[] InstrumentCount = [1, 0, 0, 0];
    private static readonly byte[] InstrumentHeader = [1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0];
    private static readonly byte[] RegionHeader = [0, 0, 127, 0, 0, 0, 127, 0, 0, 0, 0, 0];
    private static readonly byte[] WaveLink = [0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0];
    private static readonly byte[] PoolTable = [8, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0];
    private readonly MidiPlaybackFixture _midi = new();
    private readonly bool _useDls;

    /// <summary>Reuses the existing SF2/MIDI fixture and optionally adds one synthetic looping DLS instrument.</summary>
    /// <param name="useDls">Whether the selected bank uses the original DLS conversion path.</param>
    public MidiBatchBankFixture(bool useDls)
    {
        _useDls = useDls;
        Root = Path.GetDirectoryName(_midi.MidiPath)!;
        BankPath = useDls ? Path.Combine(Root, "bank.dls") : _midi.BankPath;
        if (useDls) WriteBank(16000);
        var secondPath = Path.Combine(Root, "second.mid");
        File.Copy(_midi.MidiPath, secondPath);
        First = new ScanNode(NodeKind.LooseMid, "prepared.mid", _midi.MidiPath);
        Second = new ScanNode(NodeKind.LooseMid, "second.mid", secondPath);
        Options = new MidiRenderOptions(SoundFontPath: useDls ? null : BankPath,
            DlsPath: useDls ? BankPath : null);
    }

    /// <summary>The private source and output directory owned by the reused fixture.</summary>
    public string Root { get; }

    /// <summary>The exact explicit bank path selected by this test.</summary>
    public string BankPath { get; }

    /// <summary>The first original MIDI occurrence.</summary>
    public ScanNode First { get; }

    /// <summary>A separately named occurrence with byte-identical MIDI content.</summary>
    public ScanNode Second { get; }

    /// <summary>The explicit bank policy, without any dependency on a machine default.</summary>
    public MidiRenderOptions Options { get; }

    /// <summary>Replaces the selected bank with a complete tone whose amplitude distinguishes its rendered PCM.</summary>
    /// <param name="amplitude">The signed 16-bit sample peak, including zero for a silent replacement.</param>
    public void WriteBank(short amplitude)
    {
        if (!_useDls)
        {
            _midi.WriteBank(amplitude);
            return;
        }

        var samples = new byte[2048];
        for (var index = 0; index < samples.Length / 2; index++)
            BinaryPrimitives.WriteInt16LittleEndian(samples.AsSpan(index * 2),
                (short)(Math.Sin(index * Math.PI / 32) * amplitude));
        var waveSample = new byte[36];
        BinaryPrimitives.WriteUInt32LittleEndian(waveSample, 20);
        BinaryPrimitives.WriteUInt16LittleEndian(waveSample.AsSpan(4), 60);
        BinaryPrimitives.WriteUInt32LittleEndian(waveSample.AsSpan(12), 2);
        BinaryPrimitives.WriteUInt32LittleEndian(waveSample.AsSpan(16), 1);
        BinaryPrimitives.WriteUInt32LittleEndian(waveSample.AsSpan(20), 16);
        BinaryPrimitives.WriteUInt32LittleEndian(waveSample.AsSpan(32), 1024);

        var wave = Container("LIST", "wave", Chunk("fmt ", WaveFormat), Chunk("data", samples),
            Chunk("wsmp", waveSample));
        var region = Container("LIST", "rgn ", Chunk("rgnh", RegionHeader), Chunk("wlnk", WaveLink));
        var instrument = Container("LIST", "ins ", Chunk("insh", InstrumentHeader),
            Container("LIST", "lrgn", region));
        File.WriteAllBytes(BankPath, Container("RIFF", "DLS ", Chunk("colh", InstrumentCount),
            Chunk("ptbl", PoolTable), Container("LIST", "wvpl", wave), Container("LIST", "lins", instrument)));
    }

    /// <summary>Creates a valid non-MIDI source that can succeed independently of bank preparation.</summary>
    /// <returns>The exact borrowed WAVE node used in mixed-batch and cancellation assertions.</returns>
    public ScanNode CreateWave()
    {
        var path = HeaderFixtures.WriteWave(Root, "original.wav", 22050, 1, 8, 20);
        return new ScanNode(NodeKind.LooseWav, "original.wav", path);
    }

    /// <summary>Removes the reused fixture directory after all conversions and file reads finish.</summary>
    public void Dispose() => _midi.Dispose();

    /// <summary>Writes one RIFF container from independently authored child chunks without decoding any media.</summary>
    /// <param name="id">The RIFF or LIST container identifier.</param>
    /// <param name="type">The four-character container type.</param>
    /// <param name="children">Complete, already padded child chunks.</param>
    /// <returns>The complete container including its chunk header and size.</returns>
    private static byte[] Container(string id, string type, params byte[][] children)
    {
        using var body = new MemoryStream();
        body.Write(Encoding.ASCII.GetBytes(type));
        foreach (var child in children) body.Write(child);
        return Chunk(id, body.ToArray());
    }

    /// <summary>Writes a RIFF chunk with a little-endian payload size and required even-byte padding.</summary>
    /// <param name="id">The four-character chunk identifier.</param>
    /// <param name="data">The original payload whose padding is excluded from the encoded size.</param>
    /// <returns>Header, original payload and optional padding as one complete chunk.</returns>
    private static byte[] Chunk(string id, byte[] data)
    {
        using var bytes = new MemoryStream();
        using var writer = new BinaryWriter(bytes, Encoding.ASCII, leaveOpen: true);
        writer.Write(Encoding.ASCII.GetBytes(id));
        writer.Write((uint)data.Length);
        writer.Write(data);
        if ((data.Length & 1) != 0) writer.Write((byte)0);
        return bytes.ToArray();
    }
}
