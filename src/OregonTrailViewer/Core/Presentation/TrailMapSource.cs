using System.Collections.Concurrent;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Inspection;
using Slfx77.Multitool.Core.Maps;
using Slfx77.Multitool.Core.Worlds;

namespace OregonTrailViewer.Core.Presentation;

/// <summary>Adapts the trail map resource of each detected edition in the retained Oregon Trail source.</summary>
internal sealed class TrailMapSource : IWorldDocumentSource
{
    private const string TrailGroup = "oregon-trail";
    private readonly BrowserSnapshot _snapshot;
    private readonly IReadOnlyList<AssetCatalogEntry> _assets;
    private readonly Dictionary<WorldEntry, ScanNode> _maps = [];
    private readonly ConcurrentDictionary<WorldEntry, IReadOnlyDictionary<int, TrailRouteStop>> _stops = new();
    private readonly ConcurrentDictionary<WorldEntry, IReadOnlyList<TrailMapRoute>> _routes = new();
    private readonly WorldCatalog _catalog;

    internal TrailMapSource(BrowserSnapshot snapshot, IReadOnlyList<AssetCatalogEntry> assets)
    {
        _snapshot = snapshot;
        _assets = assets;
        foreach (var asset in assets)
        {
            if (asset.ConvertibleNode is not { Kind: NodeKind.RawBitmap, ResourceNameId: TrailMapArt.MapId,
                    FileNameSlug: "trail_map", ResourceInputs: { } inputs } map ||
                !inputs.TryGetFormat(map.FilePath, out var format))
            {
                continue;
            }

            var platform = format == ContainerFormat.Pe ? "Windows 95" : "Windows 3.1";
            var entry = new WorldEntry(asset.Id, platform, WorldEntryKind.Exterior, TrailGroup,
                WorldCapabilities.Map2D, CurrentGeneration);
            _maps.Add(entry, map);
        }

        WorldCatalogGroup[] groups = _maps.Count == 0 ? [] : [new(TrailGroup, "The Oregon Trail")];
        _catalog = new WorldCatalog(CurrentGeneration, groups, _maps.Keys.ToArray());
    }

    public long CurrentGeneration => _snapshot.Generation;
    internal IReadOnlyList<WorldEntry> Entries => _catalog.Entries;

    internal TrailRouteStop? GetStop(WorldEntry entry, ulong markerId) =>
        _stops.GetValueOrDefault(entry)?.GetValueOrDefault((int)(markerId & 0xFFFF));

    internal (TrailRouteStop? NextStop, TrailRouteStop? HuntStop) RouteProgress(WorldEntry entry, MapLayer layer, int miles)
    {
        var route = _routes.GetValueOrDefault(entry)?.FirstOrDefault(candidate => ReferenceEquals(candidate.Layer, layer));
        if (route is null) return default;

        // The active route descriptor during a leg is the destination. At the end, keep the final region.
        var next = route.Visits.FirstOrDefault(visit => visit.Miles > miles).Stop;
        return (next, next ?? route.Visits.LastOrDefault().Stop);
    }

    /// <summary>The miles along a route at which it reaches each stop, in travel order.</summary>
    /// <param name="entry">The shown edition.</param>
    /// <param name="layer">The shown route.</param>
    internal IReadOnlyList<int> StopMiles(WorldEntry entry, MapLayer layer) =>
        _routes.GetValueOrDefault(entry)?.FirstOrDefault(candidate => ReferenceEquals(candidate.Layer, layer)) is { } route
            ? route.Visits.Select(static visit => visit.Miles).ToArray() : [];

    internal IReadOnlyList<TrailRouteStop> PreviewStops(WorldEntry entry, MapLayer? layer)
    {
        var route = _routes.GetValueOrDefault(entry)?.FirstOrDefault(candidate => ReferenceEquals(candidate.Layer, layer));
        return route is not null
            ? route.Visits.Select(static visit => visit.Stop).ToArray()
            : _stops.GetValueOrDefault(entry)?.Values.OrderBy(static stop => stop.Id).ToArray() ?? [];
    }

    internal ScanNode? FindArtwork(WorldEntry entry, int resourceId, string slugPrefix)
    {
        if (!_maps.TryGetValue(entry, out var map)) return null;
        var directory = Path.GetDirectoryName(map.FilePath);
        return _assets.Select(asset => asset.ConvertibleNode).FirstOrDefault(node =>
            node is { Kind: NodeKind.RawBitmap, FileNameSlug: { } slug } && node.ResourceNameId == resourceId &&
            slug.StartsWith(slugPrefix, StringComparison.Ordinal) && node.ResourceLanguageId == map.ResourceLanguageId &&
            StringComparer.OrdinalIgnoreCase.Equals(directory, Path.GetDirectoryName(node.FilePath)));
    }

    public ValueTask<WorldCatalog> LoadCatalogAsync(CancellationToken cancellationToken = default)
    {
        cancellationToken.ThrowIfCancellationRequested();
        _snapshot.CancellationToken.ThrowIfCancellationRequested();
        return ValueTask.FromResult(_catalog);
    }

    public async ValueTask<WorldMapPresentation?> LoadMapAsync(WorldEntry entry,
        CancellationToken cancellationToken = default)
    {
        if (!_maps.TryGetValue(entry, out var node))
        {
            return null;
        }

        using var linked = CancellationTokenSource.CreateLinkedTokenSource(cancellationToken, _snapshot.CancellationToken);
        var token = linked.Token;
        token.ThrowIfCancellationRequested();
        await using var lease = _snapshot.AcquireLease();
        var image = await Task.Run(() => TrailMapArt.DecodeMap(node, token), token).ConfigureAwait(false);
        token.ThrowIfCancellationRequested();
        var bounds = new MapRectangle(0, 0, image.Width, image.Height);
        var coordinates = new MapCoordinateSpace(entry.Id, null, "pixels");
        var art = new MapLayer("original", "Trail map", [new MapRaster(image, bounds)], [],
            labelResourceKey: "Maps.TrailMap");
        var stops = await TrailRouteStops.ReadAsync(_snapshot.Source, _assets, node, token).ConfigureAwait(false);
        var routes = await TrailMapGeometry.ReadLayersAsync(_snapshot.Source, _assets, node,
            image.Width, image.Height, stops, token).ConfigureAwait(false);
        var layers = new List<MapLayer> { art };
        layers.AddRange(routes.Select(static route => route.Layer));
        if (routes.Count > 0)
        {
            layers.Add(new MapLayer("route-none", "Hide route", [], [], visible: false, labelResourceKey: "Maps.Route.Hide")
            {
                ExclusiveGroupId = TrailMapGeometry.RouteGroup
            });
        }

        token.ThrowIfCancellationRequested();
        _stops[entry] = stops;
        _routes[entry] = routes;
        var domain = new InspectionDomain(_snapshot.Source, CurrentGeneration, entry, this, node,
            routes.Sum(static route => route.Layer.Markers.Count));
        return new WorldMapPresentation(entry, new MapDocument(domain, coordinates, bounds,
            layers));
    }

    public ValueTask<WorldScenePresentation?> LoadSceneAsync(WorldEntry entry,
        CancellationToken cancellationToken = default)
    {
        cancellationToken.ThrowIfCancellationRequested();
        return ValueTask.FromResult<WorldScenePresentation?>(null);
    }
}
