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
    public static byte[] Convert(DownloadableSounds dls)
    {
        ArgumentNullException.ThrowIfNull(dls);

        var sf2 = new SoundFont2
        {
            Name = string.IsNullOrWhiteSpace(dls.Name) ? "OregonTrailViewer" : dls.Name
        };

        foreach (var dlsSample in dls.Samples)
        {
            sf2.Samples.Add(ConvertSample(dlsSample));
        }

        foreach (var dlsInstrument in dls.Instruments)
        {
            var (instrument, preset) = ConvertInstrument(dlsInstrument, dls.Samples);
            sf2.Instruments.Add(instrument);

            // Point the preset zone at the SF2 instrument we just added.
            var instrumentIndex = (ushort)(sf2.Instruments.Count - 1);
            foreach (var presetZone in preset.Zones)
            {
                presetZone.SetInstrument(instrumentIndex);
            }

            sf2.Presets.Add(preset);
        }

        return Sf2Writer.Write(sf2);
    }

    private static Sf2Sample ConvertSample(DlsSample dls)
    {
        var pcm16 = ToSigned16BitPcm(dls.SampleData.Span, dls.BytesPerSample);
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

    private static (Sf2Instrument Instrument, Sf2Preset Preset) ConvertInstrument(
        DlsInstrument dls, IReadOnlyList<DlsSample> samples)
    {
        var instrument = new Sf2Instrument { Name = TrimName(dls.Name) };
        foreach (var region in dls.Regions)
        {
            instrument.Zones.Add(ConvertRegion(region, samples));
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

    private static Sf2InstrumentZone ConvertRegion(DlsRegion region, IReadOnlyList<DlsSample> samples)
    {
        var zone = new Sf2InstrumentZone();
        zone.SetKeyRange(region.KeyRange.Min, region.KeyRange.Max);
        zone.SetVelocityRange(region.VelocityRange.Min, region.VelocityRange.Max);

        var sampleIndex = region.WaveLink.TableIndex;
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

        ApplyArticulation(region.Articulation, zone);

        // SampleId generator MUST come last per the SF2 spec for instrument zones.
        zone.SetSampleId((ushort)sampleIndex);
        MoveSampleIdLast(zone);
        return zone;
    }

    private static void ApplyArticulation(DlsArticulation articulation, Sf2InstrumentZone zone)
    {
        foreach (var block in articulation.Connections)
        {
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

    private static byte[] ToSigned16BitPcm(ReadOnlySpan<byte> source, int bytesPerSample)
    {
        if (bytesPerSample == 2)
        {
            return source.ToArray();
        }

        if (bytesPerSample == 1)
        {
            var output = new byte[source.Length * 2];
            for (var i = 0; i < source.Length; i++)
            {
                var s = (short)((source[i] - 128) << 8);
                output[i * 2] = (byte)(s & 0xFF);
                output[i * 2 + 1] = (byte)((s >> 8) & 0xFF);
            }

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