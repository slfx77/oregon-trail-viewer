using System.Runtime.InteropServices;

namespace OregonTrailViewer.Core;

public static class PeResources
{
    public const ushort RtRcData = 10;
    public const ushort RtString = 6;
    public const ushort RtBitmap = 2;

    public const ushort PositionedBitmapType = 0x07d2;
    public const ushort PaletteType = 0x07d8;
    public const ushort DefaultPaletteId = 0x0258;

    private const uint LoadLibraryAsDataFile = 0x00000002u;

    public sealed class PeModule : IDisposable
    {
        private IntPtr _handle;

        internal PeModule(IntPtr handle) => _handle = handle;

        public IntPtr Handle => _handle;

        public void Dispose()
        {
            if (_handle != IntPtr.Zero)
            {
                _ = FreeLibrary(_handle);
                _handle = IntPtr.Zero;
            }
        }
    }

    public readonly record struct ResourceId(bool IsName, ushort Id, string? Name)
    {
        public static ResourceId FromIntPtr(IntPtr raw)
        {
            var value = raw.ToInt64();
            if ((value >> 16) == 0)
            {
                return new ResourceId(false, (ushort)(value & 0xFFFF), null);
            }
            var name = Marshal.PtrToStringUni(raw) ?? string.Empty;
            return new ResourceId(true, 0, name);
        }

        public override string ToString() => IsName ? Name ?? string.Empty : $"0x{Id:X4}";
    }

    public readonly record struct ResourceEntry(ResourceId Type, ResourceId Name);

    public static PeModule Load(string path)
    {
        ArgumentException.ThrowIfNullOrEmpty(path);
        var handle = LoadLibraryExW(path, IntPtr.Zero, LoadLibraryAsDataFile);
        if (handle == IntPtr.Zero)
        {
            throw new InvalidOperationException(
                $"LoadLibraryExW failed for '{path}': error 0x{Marshal.GetLastPInvokeError():X8}");
        }
        return new PeModule(handle);
    }

    public static IReadOnlyList<ResourceEntry> EnumerateResources(PeModule module)
    {
        ArgumentNullException.ThrowIfNull(module);
        var entries = new List<ResourceEntry>();

        bool TypeCallback(IntPtr hMod, IntPtr typePtr, IntPtr param)
        {
            _ = param;
            var type = ResourceId.FromIntPtr(typePtr);
            bool NameCallback(IntPtr hModInner, IntPtr typeInner, IntPtr namePtr, IntPtr paramInner)
            {
                _ = hModInner;
                _ = typeInner;
                _ = paramInner;
                entries.Add(new ResourceEntry(type, ResourceId.FromIntPtr(namePtr)));
                return true;
            }
            return EnumResourceNamesW(hMod, typePtr, NameCallback, IntPtr.Zero);
        }

        if (!EnumResourceTypesW(module.Handle, TypeCallback, IntPtr.Zero))
        {
            var err = Marshal.GetLastPInvokeError();
            if (err != 0)
            {
                throw new InvalidOperationException(
                    $"EnumResourceTypesW failed: error 0x{err:X8}");
            }
        }

        return entries;
    }

    public static byte[] LoadResource(PeModule module, ushort typeId, ushort nameId)
    {
        ArgumentNullException.ThrowIfNull(module);
        var hResInfo = FindResourceW(module.Handle, (IntPtr)nameId, (IntPtr)typeId);
        if (hResInfo == IntPtr.Zero)
        {
            throw new InvalidOperationException(
                $"FindResourceW failed for type=0x{typeId:X4} name=0x{nameId:X4}");
        }
        return LoadResourceBytes(module, hResInfo);
    }

    public static byte[] LoadResourceBytes(PeModule module, IntPtr hResInfo)
    {
        var hRes = LoadResource(module.Handle, hResInfo);
        if (hRes == IntPtr.Zero)
        {
            throw new InvalidOperationException("LoadResource failed");
        }
        var size = SizeofResource(module.Handle, hResInfo);
        var ptr = LockResource(hRes);
        if (ptr == IntPtr.Zero || size == 0)
        {
            throw new InvalidOperationException("LockResource failed");
        }
        var bytes = new byte[size];
        Marshal.Copy(ptr, bytes, 0, (int)size);
        return bytes;
    }

    public static byte[] LoadResourceBytesById(PeModule module, ResourceEntry entry)
    {
        ArgumentNullException.ThrowIfNull(module);
        if (entry.Type.IsName || entry.Name.IsName)
        {
            throw new NotSupportedException("Named resource types/names are not supported here");
        }
        var hResInfo = FindResourceW(module.Handle, (IntPtr)entry.Name.Id, (IntPtr)entry.Type.Id);
        if (hResInfo == IntPtr.Zero)
        {
            throw new InvalidOperationException(
                $"FindResourceW failed for type=0x{entry.Type.Id:X4} name=0x{entry.Name.Id:X4}");
        }
        return LoadResourceBytes(module, hResInfo);
    }

    [UnmanagedFunctionPointer(CallingConvention.StdCall, CharSet = CharSet.Unicode)]
    private delegate bool EnumResTypeProc(IntPtr hModule, IntPtr lpType, IntPtr lParam);

    [UnmanagedFunctionPointer(CallingConvention.StdCall, CharSet = CharSet.Unicode)]
    private delegate bool EnumResNameProc(IntPtr hModule, IntPtr lpType, IntPtr lpName, IntPtr lParam);

    [DllImport("kernel32.dll", EntryPoint = "LoadLibraryExW", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern IntPtr LoadLibraryExW(string lpLibFileName, IntPtr hFile, uint dwFlags);

    [DllImport("kernel32.dll", SetLastError = true)]
    [return: MarshalAs(UnmanagedType.Bool)]
    private static extern bool FreeLibrary(IntPtr hModule);

    [DllImport("kernel32.dll", EntryPoint = "FindResourceW", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern IntPtr FindResourceW(IntPtr hModule, IntPtr lpName, IntPtr lpType);

    [DllImport("kernel32.dll", EntryPoint = "LoadResource", SetLastError = true)]
    private static extern IntPtr LoadResource(IntPtr hModule, IntPtr hResInfo);

    [DllImport("kernel32.dll", EntryPoint = "LockResource")]
    private static extern IntPtr LockResource(IntPtr hResData);

    [DllImport("kernel32.dll", EntryPoint = "SizeofResource", SetLastError = true)]
    private static extern uint SizeofResource(IntPtr hModule, IntPtr hResInfo);

    [DllImport("kernel32.dll", EntryPoint = "EnumResourceTypesW", CharSet = CharSet.Unicode, SetLastError = true)]
    [return: MarshalAs(UnmanagedType.Bool)]
    private static extern bool EnumResourceTypesW(IntPtr hModule, EnumResTypeProc lpEnumFunc, IntPtr lParam);

    [DllImport("kernel32.dll", EntryPoint = "EnumResourceNamesW", CharSet = CharSet.Unicode, SetLastError = true)]
    [return: MarshalAs(UnmanagedType.Bool)]
    private static extern bool EnumResourceNamesW(IntPtr hModule, IntPtr lpType, EnumResNameProc lpEnumFunc, IntPtr lParam);
}
