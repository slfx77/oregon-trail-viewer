using System.Buffers.Binary;
using System.Numerics;
using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Maps;

namespace OregonTrailViewer.Core.Presentation;

internal sealed record TrailMapRoute(MapLayer Layer, IReadOnlyList<TrailRouteVisit> Visits);

/// <summary>Reads the route polylines referenced by the original trail-map composite descriptor.</summary>
internal static class TrailMapGeometry
{
    private const ushort CompositeType = 0x07D6;
    private const ushort CompositeId = 0x0FA2;
    private const ushort PolylineType = 0x07D9;
    internal const string RouteGroup = "route";
    internal const int MilesPerPoint = 10;
    private static readonly MapMarkerStyle StopMarkers = new() { LabelMinimumScale = 3.25 };
    private static readonly string[] RouteNames =
    [
        "Fort Bridger and Fort Walla Walla", "Fort Walla Walla", "Fort Bridger", "Direct route"
    ];

    internal static async Task<IReadOnlyList<TrailMapRoute>> ReadLayersAsync(IAssetSource source,
        IReadOnlyList<AssetCatalogEntry> assets, ScanNode map, int width, int height,
        IReadOnlyDictionary<int, TrailRouteStop> stops, CancellationToken token)
    {
        var directory = Path.GetDirectoryName(map.FilePath);
        var candidates = assets.Where(asset =>
            StringComparer.OrdinalIgnoreCase.Equals(directory, Path.GetDirectoryName(asset.SourcePath)));
        var descriptors = candidates.Where(asset => Matches(asset, CompositeType, CompositeId) && asset.SizeBytes is >= 18 and <= 32)
            .ToArray();
        var descriptor = descriptors.FirstOrDefault(asset => asset.Resource!.Value.LanguageId == map.ResourceLanguageId)
            ?? (descriptors.Length == 1 ? descriptors[0] : null);
        if (descriptor is null)
        {
            return [];
        }

        var bytes = await ReadAsync(source, descriptor, token).ConfigureAwait(false);
        var left = ReadInt16(bytes, 0);
        var top = ReadInt16(bytes, 2);
        if (ReadInt16(bytes, 4) != width || ReadInt16(bytes, 6) != height || ReadInt16(bytes, 8) != TrailMapArt.MapId)
        {
            return [];
        }

        var routes = new List<TrailMapRoute>(RouteNames.Length);
        for (var index = 0; index < RouteNames.Length; index++)
        {
            token.ThrowIfCancellationRequested();
            var id = BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(10 + index * 2, 2));
            var line = candidates.SingleOrDefault(asset => Matches(asset, PolylineType, id) &&
                asset.Resource!.Value.LanguageId == descriptor.Resource!.Value.LanguageId &&
                StringComparer.Ordinal.Equals(asset.SourcePath, descriptor.SourcePath));
            if (line is not { SizeBytes: >= 8 and <= 832 } || line.SizeBytes % 4 != 0)
            {
                continue;
            }

            var positions = await ReadAsync(source, line, token).ConfigureAwait(false);
            var points = new MapPoint[positions.Length / 4];
            for (var point = 0; point < points.Length; point++)
            {
                points[point] = new MapPoint(ReadInt16(positions, point * 4) - left,
                    ReadInt16(positions, point * 4 + 2) - top);
            }
            if (points.Any(point => point.X < 0 || point.X >= width || point.Y < 0 || point.Y >= height))
            {
                continue;
            }

            // A dark casing over pale terrain and white core over dark terrain both remain visible at small scales.
            MapShape[] shapes =
            [
                new(MapShapeKind.Polyline, points, new Vector4(0, 0, 0, 1), strokeWidth: 5),
                new(MapShapeKind.Polyline, points, Vector4.One, strokeWidth: 2)
            ];
            var visits = TrailRouteStops.Follow(stops, viaBridger: index is 0 or 2, viaWallaWalla: index is 0 or 1);
            var layer = new MapLayer($"route-{id:X4}", RouteNames[index], [], shapes,
                visible: index == RouteNames.Length - 1, labelResourceKey: $"Maps.Route.{index}")
            {
                ExclusiveGroupId = RouteGroup,
                MarkerStyle = StopMarkers,
                Markers = visits.Select(visit => new MapMarker(((ulong)id << 16) | (uint)visit.Stop.Id,
                    points[Math.Min(visit.Miles / MilesPerPoint, points.Length - 1)], visit.Stop.Name)).ToArray()
            };
            routes.Add(new TrailMapRoute(layer, visits));
        }
        return routes;
    }

    internal static bool Matches(AssetCatalogEntry asset, ushort type, ushort id) =>
        asset.Resource is { Type.IsName: false, Name.IsName: false } resource &&
        resource.Type.Id == type && resource.Name.Id == id;

    internal static async Task<byte[]> ReadAsync(IAssetSource source, AssetCatalogEntry asset, CancellationToken token)
    {
        var bytes = new byte[checked((int)asset.SizeBytes)];
        await using var stream = await source.OpenReadAsync(new AssetReference(source.Id, asset.Id), token)
            .ConfigureAwait(false);
        await stream.ReadExactlyAsync(bytes, token).ConfigureAwait(false);
        return bytes;
    }

    private static short ReadInt16(byte[] bytes, int offset) => BinaryPrimitives.ReadInt16LittleEndian(bytes.AsSpan(offset, 2));
}
