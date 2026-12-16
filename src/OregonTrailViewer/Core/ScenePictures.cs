namespace OregonTrailViewer.Core;

/// <summary>
///     The pieces of the three moving scenes: the wagon view of the trail, the river crossing and the raft ride on the
///     Columbia. Both editions hold the same pictures. The names are those of the original's source.
/// </summary>
internal static class ScenePictures
{
    internal static void AddTo(Dictionary<ushort, RawBitmapDefinition> map)
    {
        AddWagonView(map);
        AddRiverCrossing(map);
        AddRafting(map);
    }

    // The sixth picture of this group, 0x3B11, is registered with the unused ones: nothing in the original loads it.
    private static void AddWagonView(Dictionary<ushort, RawBitmapDefinition> map)
    {
        const string scenery = "Overland travel background";
        const string wagon = "Overland travel sprite";
        Add(0x3B2E, scenery, 637, 14, "Travel mountains", "travel_mountains");
        Add(0x3B2F, scenery, 787, 6, "Travel grass", "travel_grass");
        for (var frame = 0; frame < 5; frame++)
        {
            Add(0x3AFE + frame, wagon, 67, 25, $"Travel wagon walking frame {frame + 1}", $"travel_frame_{frame}");
        }

        Add(0x3B12, wagon, 67, 25, "Travel camp", "travel_camp");
        Add(0x3B13, wagon, 67, 25, "Travel broken wheel", "travel_broken_wheel");
        Add(0x3B14, wagon, 67, 25, "Travel broken tongue", "travel_broken_tongue");
        Add(0x3B15, wagon, 67, 25, "Travel broken axle", "travel_broken_axle");
        Add(0x3B16, wagon, 67, 25, "Travel wagon fire", "travel_wagon_fire");
        Add(0x3B17, wagon, 67, 25, "Travel lost ox", "travel_lost_ox");

        void Add(int id, string category, int width, int height, string label, string slug) =>
            ScenePictures.Add(map, id, category, width, height, label, slug);
    }

    private static void AddRiverCrossing(Dictionary<ushort, RawBitmapDefinition> map)
    {
        const string bank = "River crossing layer";
        const string wagon = "River crossing wagon";
        const string lost = "River crossing crash piece";
        Add(0x4E36, "River crossing backdrop", 300, 177, null, "river_crossing_backdrop");
        Add(0x4E37, bank, 110, 74, "River near bank", "river_near_bank");
        Add(0x4E38, bank, 110, 74, "River far bank", "river_far_bank");
        Add(0x4E2F, wagon, 436, 69, "River wagon fording (4 frames)", "river_ford_wagon_4frames");
        Add(0x4E2C, wagon, 109, 69, "River ferry", "river_ferry_wagon");
        Add(0x4E2A, wagon, 109, 69, "River wagon floating", "river_float_wagon");
        Add(0x4E30, wagon, 327, 69, "River wagon sinking at the ford (3 frames)", "river_ford_sinking_3frames");
        Add(0x4E2D, wagon, 218, 69, "River ferry breaking (2 frames)", "river_ferry_breaking_2frames");
        Add(0x4E2B, wagon, 109, 69, "River floating wagon tipping", "river_float_tipping");
        Add(0x4E32, lost, 53, 24, "River lost ox", "river_lost_ox");
        Add(0x4E33, lost, 37, 19, "River lost wagon corner", "river_lost_wagon_corner");
        Add(0x4E34, lost, 32, 27, "River lost barrel", "river_lost_barrel");
        Add(0x4E35, lost, 18, 14, "River lost hat", "river_lost_hat");

        void Add(int id, string category, int width, int height, string? label, string slug) =>
            ScenePictures.Add(map, id, category, width, height, label, slug);
    }

    private static void AddRafting(Dictionary<ushort, RawBitmapDefinition> map)
    {
        const string moving = "Rafting sprite";
        Add(0x0BB8, "Rafting background", 541, 384, null, "rafting_background");
        Add(0x0C1C, moving, 432, 61, "Rafting raft", "rafting_raft");
        Add(0x0C1D, moving, 378, 24, "Rafting rock 1", "rafting_rock_1");
        Add(0x0C1E, moving, 315, 23, "Rafting rock 2", "rafting_rock_2");
        Add(0x0C1F, moving, 434, 28, "Rafting rock 3", "rafting_rock_3");
        Add(0x0C20, moving, 11, 11, "Rafting progress marker", "rafting_progress_marker");
        // Two rows of eight frames: the cliffs of the left bank and of the right one.
        Add(0x0C21, "Rafting cliffs", 576, 152, null, "rafting_cliffs");

        void Add(int id, string category, int width, int height, string? label, string slug) =>
            ScenePictures.Add(map, id, category, width, height, label, slug);
    }

    private static void Add(Dictionary<ushort, RawBitmapDefinition> map, int id, string category, int width, int height,
        string? label, string slug) =>
        map[(ushort)id] = new RawBitmapDefinition((ushort)id, category, width, height, label, slug);
}
