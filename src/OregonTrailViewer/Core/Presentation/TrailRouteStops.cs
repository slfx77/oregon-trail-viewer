using System.Buffers.Binary;
using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Assets;

namespace OregonTrailViewer.Core.Presentation;

internal sealed record TrailRouteStop(int Id, string Name, int Kind, int Next, int Distance,
    int Alternate, int AlternateDistance, IReadOnlyList<ushort> Illustrations)
{
    internal bool IsCrossing => Kind == 1;
}

internal readonly record struct TrailRouteVisit(TrailRouteStop Stop, int Miles);

/// <summary>Reads the shipped route links, distances, names and location artwork identities.</summary>
internal static class TrailRouteStops
{
    private const ushort DescriptorType = 0x01F4;
    private const int FirstDescriptor = 0x04B0;
    private const int DescriptorBytes = 0x013C;

    internal static async Task<IReadOnlyDictionary<int, TrailRouteStop>> ReadAsync(IAssetSource source,
        IReadOnlyList<AssetCatalogEntry> assets, ScanNode map, CancellationToken token)
    {
        var directory = Path.GetDirectoryName(map.FilePath);
        var siblings = assets.Where(asset => StringComparer.OrdinalIgnoreCase.Equals(directory,
            Path.GetDirectoryName(asset.SourcePath))).ToArray();
        var stops = new Dictionary<int, TrailRouteStop>();
        foreach (var descriptor in siblings.Where(asset => asset.SizeBytes == DescriptorBytes &&
            asset.Resource is { Type.IsName: false, Name.IsName: false } resource &&
            resource.Type.Id == DescriptorType && resource.Name.Id >= FirstDescriptor))
        {
            token.ThrowIfCancellationRequested();
            var resource = descriptor.Resource!.Value;
            if (map.ResourceLanguageId is { } language && resource.LanguageId != language) continue;
            var id = resource.Name.Id - FirstDescriptor;
            var bytes = await TrailMapGeometry.ReadAsync(source, descriptor, token).ConfigureAwait(false);
            if (Read(bytes, 0) != id || id > 64) continue;

            var stringId = (id + 0x0D) << 4;
            var block = (ushort)(stringId / 16 + 1);
            var titleBlock = siblings.FirstOrDefault(asset => TrailMapGeometry.Matches(asset, PeResources.RtString, block)
                && asset.Resource!.Value.LanguageId == resource.LanguageId &&
                StringComparer.Ordinal.Equals(descriptor.SourcePath, asset.SourcePath));
            titleBlock ??= siblings.FirstOrDefault(asset => TrailMapGeometry.Matches(asset, PeResources.RtString, block)
                && asset.Resource!.Value.LanguageId == resource.LanguageId);
            if (titleBlock is not { SizeBytes: > 0 and <= 131072 }) continue;

            var text = await TrailMapGeometry.ReadAsync(source, titleBlock, token).ConfigureAwait(false);
            var name = StringTableConverter.ParseStringBlock(text, block, StringTableLayout.Utf16Block16, token)
                .FirstOrDefault(value => value.Id == stringId).Value;
            if (string.IsNullOrWhiteSpace(name)) continue;

            ushort[] illustrations = new ushort[6];
            for (var index = 0; index < illustrations.Length; index++)
            {
                illustrations[index] = BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(0x124 + index * 2, 2));
            }
            stops.TryAdd(id, new TrailRouteStop(id, name, Read(bytes, 2), Read(bytes, 0x12), Read(bytes, 0x14),
                Read(bytes, 0x16), Read(bytes, 0x18), illustrations));
        }
        return stops;
    }

    internal static IReadOnlyList<TrailRouteVisit> Follow(IReadOnlyDictionary<int, TrailRouteStop> stops,
        bool viaBridger, bool viaWallaWalla)
    {
        var visits = new List<TrailRouteVisit>();
        var visited = new HashSet<int>();
        var next = 0;
        var miles = 0;
        while (visited.Add(next) && stops.TryGetValue(next, out var stop))
        {
            visits.Add(new TrailRouteVisit(stop, miles));
            // The authored alternates from South Pass and Grande Ronde skip the two optional forts.
            var alternate = (stop.Id == 7 && !viaBridger) || (stop.Id == 14 && !viaWallaWalla);
            next = alternate ? stop.Alternate : stop.Next;
            var distance = alternate ? stop.AlternateDistance : stop.Distance;
            if (distance <= 0) break;
            miles += distance;
        }
        return visits;
    }

    private static short Read(byte[] bytes, int offset) => BinaryPrimitives.ReadInt16LittleEndian(bytes.AsSpan(offset, 2));
}
