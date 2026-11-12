using OregonTrailViewer.Core.Sf2;

namespace OregonTrailViewer.Core.Dls;

/// <summary>
///     Converts an in-memory <see cref="DownloadableSounds" /> to a SoundFont 2.04
///     model suitable for serialization by <see cref="Sf2Writer" />.
///     Scope: the GM-oriented subset we need to render MIDI faithfully. DLS
///     wave samples become SF2 samples, DLS regions become SF2 instrument
///     zones, and each DLS instrument becomes a paired SF2 instrument + preset
///     (a single preset zone that points at the instrument). Articulation
///     connections are translated into SF2 generators where the mapping is
///     direct; unknown destinations are ignored.
/// </summary>
public static class DlsToSf2Converter
{
    /// <summary>Converts the original DLS model to the established complete SoundFont byte representation.</summary>
    /// <param name="dls">The borrowed sample, instrument and articulation model.</param>
    /// <returns>The serialized SoundFont with the existing PCM and generator mappings.</returns>
    /// <exception cref="NotSupportedException">A sample declares an unimplemented format or sample width.</exception>
    /// <exception cref="InvalidDataException">A sample rate or complete-frame extent is invalid, or an identifier exceeds the SoundFont field.</exception>
    public static byte[] Convert(DownloadableSounds dls)
    {
        ArgumentNullException.ThrowIfNull(dls);
        return Sf2Writer.Write(CreateModel(dls, default));
    }

    /// <summary>Converts DLS into sequential SoundFont output without allocating the complete encoded bank.</summary>
    /// <param name="dls">The borrowed model, which must remain unchanged until conversion completes.</param>
    /// <param name="destination">A borrowed writable stream; it need not seek and remains open.</param>
    /// <param name="cancellationToken">Cancels model conversion and bounded serialization writes.</param>
    /// <remarks>
    /// The existing sample conversion still allocates signed 16-bit PCM for each sample.
    /// A failed write may leave a partial prefix in the caller-owned destination.
    /// </remarks>
    /// <exception cref="NotSupportedException">A sample declares an unimplemented format or sample width.</exception>
    /// <exception cref="InvalidDataException">A sample rate or complete-frame extent is invalid, or an identifier exceeds the SoundFont field.</exception>
    public static void Convert(DownloadableSounds dls, Stream destination, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(dls);
        ArgumentNullException.ThrowIfNull(destination);
        if (!destination.CanWrite)
            throw new ArgumentException("The SoundFont destination must be writable.", nameof(destination));
        cancellationToken.ThrowIfCancellationRequested();
        var soundFont = CreateModel(dls, cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        Sf2Writer.Write(soundFont, destination, cancellationToken);
    }

    /// <summary>Builds the original SoundFont model once for either serialization route.</summary>
    /// <param name="dls">The borrowed DLS model whose contents and ordering are preserved.</param>
    /// <param name="token">Cancellation checked between samples, instruments and zones.</param>
    /// <returns>The converted sample and generator model.</returns>
    private static SoundFont2 CreateModel(DownloadableSounds dls, CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        var sf2 = new SoundFont2
        {
            Name = string.IsNullOrWhiteSpace(dls.Name) ? "OregonTrailViewer" : dls.Name
        };

        foreach (var dlsSample in dls.Samples)
        {
            token.ThrowIfCancellationRequested();
            sf2.Samples.Add(ConvertSample(dlsSample, token));
        }

        foreach (var dlsInstrument in dls.Instruments)
        {
            token.ThrowIfCancellationRequested();
            var instrumentIndex = sf2.Instruments.Count;
            if (instrumentIndex > ushort.MaxValue)
                throw new InvalidDataException("The DLS instrument identifier exceeds the SoundFont unsigned sixteen-bit limit.");
            var (instrument, preset) = ConvertInstrument(dlsInstrument, dls.Samples, token);
            sf2.Instruments.Add(instrument);

            // Point the preset zone at the SF2 instrument we just added.
            foreach (var presetZone in preset.Zones)
            {
                token.ThrowIfCancellationRequested();
                presetZone.SetInstrument((ushort)instrumentIndex);
            }

            sf2.Presets.Add(preset);
        }

        token.ThrowIfCancellationRequested();
        return sf2;
    }

    /// <summary>Admits supported PCM before borrowing sample bytes and preserves its metadata and conversion arithmetic.</summary>
    /// <param name="dls">The borrowed DLS sample and its default loop metadata.</param>
    /// <param name="token">Cancellation around copying and during eight-bit expansion.</param>
    /// <returns>A SoundFont sample owning its converted PCM.</returns>
    /// <exception cref="NotSupportedException">The sample declares an unimplemented format or width.</exception>
    /// <exception cref="InvalidDataException">The sample rate or complete-frame extent is invalid.</exception>
    private static Sf2Sample ConvertSample(DlsSample dls, CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        DlsSample.ValidatePcm(dls.FormatTag, dls.BytesPerSample, dls.SampleRate, dls.SampleData.Length);
        var pcm16 = ToSigned16BitPcm(dls.SampleData.Span, dls.BytesPerSample, token);
        var sample = new Sf2Sample
        {
            Name = TrimName(dls.Name),
            Data = pcm16,
            SampleRate = (uint)dls.SampleRate,
            OriginalPitch = (byte)Math.Clamp(dls.WaveSample.UnityNote, 0, 127),
            PitchCorrection = ClampFineTune(dls.WaveSample.FineTune),
            SampleType = Sf2SampleType.Mono
        };
        if (dls.WaveSample.Loops.Count > 0)
        {
            var loop = dls.WaveSample.Loops[0];
            sample.StartLoop = (uint)Math.Max(0, loop.Start);
            sample.EndLoop = Math.Max(sample.StartLoop, (uint)(loop.Start + loop.Length));
        }

        return sample;
    }

    /// <summary>Creates the original paired instrument and preset without changing region order.</summary>
    /// <param name="dls">The instrument whose bank and program mappings are retained.</param>
    /// <param name="samples">The original sample table used by region references.</param>
    /// <param name="token">Cancellation checked before converting each region.</param>
    /// <returns>The paired SoundFont instrument and preset.</returns>
    private static (Sf2Instrument Instrument, Sf2Preset Preset) ConvertInstrument(
        DlsInstrument dls, IReadOnlyList<DlsSample> samples, CancellationToken token)
    {
        var instrument = new Sf2Instrument { Name = TrimName(dls.Name) };
        foreach (var region in dls.Regions)
        {
            token.ThrowIfCancellationRequested();
            instrument.Zones.Add(ConvertRegion(region, samples, token));
        }

        var preset = new Sf2Preset
        {
            Name = TrimName(dls.Name),
            Program = (ushort)(dls.Program & 0x7F),
            Bank = dls.IsDrumKit ? (ushort)128 : (ushort)(dls.BankMsb & 0x7F)
        };
        preset.Zones.Add(new Sf2PresetZone());
        return (instrument, preset);
    }

    /// <summary>Maps one region while preserving generator values and the required final sample identifier.</summary>
    /// <param name="region">The original key, velocity, loop and articulation settings.</param>
    /// <param name="samples">The original sample table used for default comparisons.</param>
    /// <param name="token">Cancellation checked during articulation conversion.</param>
    /// <returns>The existing SoundFont zone representation.</returns>
    private static Sf2InstrumentZone ConvertRegion(DlsRegion region, IReadOnlyList<DlsSample> samples, CancellationToken token)
    {
        var zone = new Sf2InstrumentZone();
        zone.SetKeyRange(region.KeyRange.Min, region.KeyRange.Max);
        zone.SetVelocityRange(region.VelocityRange.Min, region.VelocityRange.Max);

        var sampleIndex = region.WaveLink.TableIndex;
        if ((uint)sampleIndex > ushort.MaxValue)
            throw new InvalidDataException("The DLS sample identifier exceeds the SoundFont unsigned sixteen-bit limit.");
        var referencedSample = samples[sampleIndex];

        // Per-region wsmp overrides. Only emit generators where the region
        // value differs from the sample's defaults to keep the SF2 clean.
        var regionUnity = (byte)Math.Clamp(region.WaveSample.UnityNote, 0, 127);
        var sampleUnity = (byte)Math.Clamp(referencedSample.WaveSample.UnityNote, 0, 127);
        if (regionUnity != sampleUnity)
        {
            zone.SetGenerator(Sf2Generator.OverridingRootKey, regionUnity);
        }

        var regionFine = ClampFineTune(region.WaveSample.FineTune);
        var sampleFine = ClampFineTune(referencedSample.WaveSample.FineTune);
        if (regionFine != sampleFine)
        {
            zone.SetGenerator(Sf2Generator.FineTune, regionFine);
        }

        if (region.WaveSample.Loops.Count > 0)
        {
            var mode = region.WaveSample.Loops[0].Type switch
            {
                DlsLoopType.Release => Sf2SampleMode.LoopThenRelease,
                _ => Sf2SampleMode.ContinuousLoop
            };
            zone.SetGenerator(Sf2Generator.SampleModes, (short)mode);
        }

        if (region.KeyGroup != 0)
        {
            zone.SetGenerator(Sf2Generator.ExclusiveClass, (short)region.KeyGroup);
        }

        ApplyArticulation(region.Articulation, zone, token);

        // SampleId generator MUST come last per the SF2 spec for instrument zones.
        zone.SetSampleId((ushort)sampleIndex);
        MoveSampleIdLast(zone);
        return zone;
    }

    /// <summary>Retains the original constant-connection mapping and ignores unsupported destinations.</summary>
    /// <param name="articulation">The borrowed connection sequence.</param>
    /// <param name="zone">The converted zone receiving mapped generators.</param>
    /// <param name="token">Cancellation checked before each connection.</param>
    private static void ApplyArticulation(DlsArticulation articulation, Sf2InstrumentZone zone, CancellationToken token)
    {
        foreach (var block in articulation.Connections)
        {
            token.ThrowIfCancellationRequested();
            // Only convert unmodulated constant connections. DLS uses
            // source=None + control=None for "default value on destination".
            var isConstant = block.Source == (ushort)DlsSource.None
                             && block.Control == (ushort)DlsSource.None
                             && block.Transform == 0;
            if (!isConstant) continue;

            var generator = MapDestination((DlsDestination)block.Destination);
            if (generator is null) continue;

            var value = ScaleForDestination((DlsDestination)block.Destination, block.Scale);
            zone.SetGenerator(generator.Value, value);
        }
    }

    private static Sf2Generator? MapDestination(DlsDestination destination)
    {
        return destination switch
        {
            DlsDestination.EG1AttackTime => Sf2Generator.AttackVolEnv,
            DlsDestination.EG1DecayTime => Sf2Generator.DecayVolEnv,
            DlsDestination.EG1ReleaseTime => Sf2Generator.ReleaseVolEnv,
            DlsDestination.EG1SustainLevel => Sf2Generator.SustainVolEnv,
            DlsDestination.EG1DelayTime => Sf2Generator.DelayVolEnv,
            DlsDestination.EG1HoldTime => Sf2Generator.HoldVolEnv,
            DlsDestination.EG2AttackTime => Sf2Generator.AttackModEnv,
            DlsDestination.EG2DecayTime => Sf2Generator.DecayModEnv,
            DlsDestination.EG2ReleaseTime => Sf2Generator.ReleaseModEnv,
            DlsDestination.EG2SustainLevel => Sf2Generator.SustainModEnv,
            DlsDestination.EG2DelayTime => Sf2Generator.DelayModEnv,
            DlsDestination.EG2HoldTime => Sf2Generator.HoldModEnv,
            DlsDestination.Pan => Sf2Generator.Pan,
            DlsDestination.FilterCutoff => Sf2Generator.InitialFilterFc,
            DlsDestination.FilterQ => Sf2Generator.InitialFilterQ,
            DlsDestination.LfoFrequency => Sf2Generator.FreqModLfo,
            DlsDestination.LfoStartDelay => Sf2Generator.DelayModLfo,
            DlsDestination.VibLfoFrequency => Sf2Generator.FreqVibLfo,
            DlsDestination.VibLfoStartDelay => Sf2Generator.DelayVibLfo,
            DlsDestination.ChorusGain => Sf2Generator.ChorusEffectsSend,
            DlsDestination.ReverbGain => Sf2Generator.ReverbEffectsSend,
            DlsDestination.Gain => Sf2Generator.InitialAttenuation,
            _ => null
        };
    }

    private static short ScaleForDestination(DlsDestination destination, int scale)
    {
        switch (destination)
        {
            case DlsDestination.Gain:
                // DLS gain: 32-bit units of 1/655360 dB. SF2 attenuation: cB (0.1 dB per unit).
                // Gain attenuates when negative; SF2 attenuation is positive = quieter.
                // scale / 65536 = dB (since 16 = 1/65536 dB scale factor for the high bits).
                var db = scale / 65536.0;
                var attenuationCb = -db * 10;
                return (short)Math.Clamp(attenuationCb, 0, 1440);

            case DlsDestination.Pan:
                // DLS pan: 1/1000 %, range -50000..50000. SF2: -500..500 (0.1%).
                return (short)Math.Clamp(scale / 100, -500, 500);

            case DlsDestination.ChorusGain:
            case DlsDestination.ReverbGain:
                // DLS 1/1000 %, SF2 0..1000 (0.1%).
                return (short)Math.Clamp(scale / 100, 0, 1000);

            case DlsDestination.FilterQ:
                // DLS Q in cB, SF2 same.
                return (short)Math.Clamp(scale / 65536, 0, 960);

            default:
                // Time constants (EG*, LFO*): DLS stores in timecents, scale is
                // the 32-bit fixed-point with 16-bit fractional part.
                return (short)Math.Clamp(scale / 65536, short.MinValue, short.MaxValue);
        }
    }

    /// <summary>Copies signed sixteen-bit samples or expands unsigned eight-bit samples with unchanged arithmetic.</summary>
    /// <param name="source">The borrowed encoded sample payload.</param>
    /// <param name="bytesPerSample">The original DLS sample width, limited to one or two bytes.</param>
    /// <param name="token">Cancellation checked around copies and after at most 32 KiB of eight-bit input.</param>
    /// <returns>The same signed little-endian PCM bytes produced by the original converter.</returns>
    private static byte[] ToSigned16BitPcm(ReadOnlySpan<byte> source, int bytesPerSample, CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        if (bytesPerSample == 2)
        {
            var copy = source.ToArray();
            token.ThrowIfCancellationRequested();
            return copy;
        }

        if (bytesPerSample == 1)
        {
            var output = new byte[source.Length * 2];
            for (var i = 0; i < source.Length; i++)
            {
                if ((i & 0x7FFF) == 0) token.ThrowIfCancellationRequested();
                var s = (short)((source[i] - 128) << 8);
                output[i * 2] = (byte)(s & 0xFF);
                output[i * 2 + 1] = (byte)((s >> 8) & 0xFF);
            }

            token.ThrowIfCancellationRequested();
            return output;
        }

        throw new NotSupportedException($"Unsupported DLS bytes-per-sample: {bytesPerSample}");
    }

    private static sbyte ClampFineTune(short fineTune)
    {
        return (sbyte)Math.Clamp((int)fineTune, -99, 99);
    }

    private static string TrimName(string name)
    {
        var trimmed = name.Trim();
        if (trimmed.Length > 19) trimmed = trimmed[..19];
        return trimmed;
    }

    private static void MoveSampleIdLast(Sf2InstrumentZone zone)
    {
        var sampleIdIndex = -1;
        for (var i = 0; i < zone.Generators.Count; i++)
        {
            if (zone.Generators[i].Type == Sf2Generator.SampleId)
            {
                sampleIdIndex = i;
                break;
            }
        }

        if (sampleIdIndex < 0 || sampleIdIndex == zone.Generators.Count - 1) return;
        var entry = zone.Generators[sampleIdIndex];
        zone.Generators.RemoveAt(sampleIdIndex);
        zone.Generators.Add(entry);
    }
}
