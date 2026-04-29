namespace OregonTrailViewer.Core.Converters;

internal static class OutputPathNames
{
    public static string ContainerKey(string path)
    {
        var fileName = Path.GetFileName(path);
        if (string.IsNullOrEmpty(fileName))
        {
            fileName = Path.GetFileNameWithoutExtension(path);
        }

        if (string.IsNullOrEmpty(fileName))
        {
            fileName = "container";
        }

        foreach (var invalid in Path.GetInvalidFileNameChars())
        {
            fileName = fileName.Replace(invalid, '_');
        }

        return fileName;
    }
}
