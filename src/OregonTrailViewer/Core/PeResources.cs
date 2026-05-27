using System.Runtime.InteropServices;

namespace OregonTrailViewer.Core;

public static class PeResources
{
    public const ushort RtRcData = 10;
    public const ushort RtString = 6;
    public const ushort RtBitmap = 2;
    public const ushort RtCursor = 1;
    public const ushort RtIcon = 3;
    public const ushort RtGroupCursor = 12;
    public const ushort RtGroupIcon = 14;

    public const ushort PositionedBitmapType = 0x07d2;
    public const ushort PaletteType = 0x07d8;
    public const ushort DefaultPaletteId = 0x0258;

    public static PeModule Load(string path)
    {
        ArgumentException.ThrowIfNullOrEmpty(path);
        var handle = PeModule.LoadLibraryExW(path, IntPtr.Zero, PeModule.LoadLibraryAsDataFile);
        if (handle == IntPtr.Zero)
        {
            throw new InvalidOperationException(
                $"LoadLibraryExW failed for '{path}': error 0x{Marshal.GetLastPInvokeError():X8}");
        }

        return new PeModule(handle);
    }

    public sealed class PeModule : IResourceContainer
    {
        internal const uint LoadLibraryAsDataFile = 0x00000002u;

        internal PeModule(IntPtr handle)
        {
            Handle = handle;
        }

        public IntPtr Handle { get; private set; }

#pragma warning disable S2325 // Interface implementation — must be instance.
        public ContainerFormat Format => ContainerFormat.Pe;
#pragma warning restore S2325

        public void Dispose()
        {
            if (Handle != IntPtr.Zero)
            {
                _ = FreeLibrary(Handle);
                Handle = IntPtr.Zero;
            }
        }

        public IReadOnlyList<ResourceEntry> EnumerateResources()
        {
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

            if (!EnumResourceTypesW(Handle, TypeCallback, IntPtr.Zero))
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

        public byte[] LoadResource(ushort typeId, ushort nameId)
        {
            var hResInfo = FindResourceW(Handle, nameId, typeId);
            if (hResInfo == IntPtr.Zero)
            {
                throw new InvalidOperationException(
                    $"FindResourceW failed for type=0x{typeId:X4} name=0x{nameId:X4}");
            }

            return ReadResourceBytes(hResInfo);
        }

        public uint GetResourceSize(ushort typeId, ushort nameId)
        {
            var hResInfo = FindResourceW(Handle, nameId, typeId);
            return hResInfo == IntPtr.Zero ? 0u : SizeofResource(Handle, hResInfo);
        }

        public byte[] LoadResourcePreview(ushort typeId, ushort nameId, int maxBytes)
        {
            if (maxBytes <= 0) return [];
            var hResInfo = FindResourceW(Handle, nameId, typeId);
            if (hResInfo == IntPtr.Zero) return [];
            var size = SizeofResource(Handle, hResInfo);
            if (size == 0) return [];
            var hRes = LoadResourceHandle(Handle, hResInfo);
            if (hRes == IntPtr.Zero) return [];
            var ptr = LockResource(hRes);
            if (ptr == IntPtr.Zero) return [];
            var count = Math.Min(maxBytes, (int)size);
            var bytes = new byte[count];
            Marshal.Copy(ptr, bytes, 0, count);
            return bytes;
        }

        public byte[] LoadResourceBytesById(ResourceEntry entry)
        {
            if (entry.Type.IsName)
            {
                throw new NotSupportedException("Named resource types are not supported here");
            }

            if (entry.Name.IsName)
            {
                // Named RT_RCDATA payloads (e.g. BMP_SNAKE_RIVERSNOW in
                // OREGON32.DLL) are looked up by passing a wide-string pointer
                // to FindResourceW. Free the marshaled buffer in finally so a
                // throw from FindResourceW/ReadResourceBytes does not leak it.
                var namePtr = Marshal.StringToHGlobalUni(entry.Name.Name ?? string.Empty);
                try
                {
                    var hResInfo = FindResourceW(Handle, namePtr, entry.Type.Id);
                    if (hResInfo == IntPtr.Zero)
                    {
                        throw new InvalidOperationException(
                            $"FindResourceW failed for type=0x{entry.Type.Id:X4} name='{entry.Name.Name}'");
                    }

                    return ReadResourceBytes(hResInfo);
                }
                finally
                {
                    Marshal.FreeHGlobal(namePtr);
                }
            }

            var numericHResInfo = FindResourceW(Handle, entry.Name.Id, entry.Type.Id);
            if (numericHResInfo == IntPtr.Zero)
            {
                throw new InvalidOperationException(
                    $"FindResourceW failed for type=0x{entry.Type.Id:X4} name=0x{entry.Name.Id:X4}");
            }

            return ReadResourceBytes(numericHResInfo);
        }

        private byte[] ReadResourceBytes(IntPtr hResInfo)
        {
            var hRes = LoadResourceHandle(Handle, hResInfo);
            if (hRes == IntPtr.Zero)
            {
                throw new InvalidOperationException("LoadResource failed");
            }

            var size = SizeofResource(Handle, hResInfo);
            var ptr = LockResource(hRes);
            if (ptr == IntPtr.Zero || size == 0)
            {
                throw new InvalidOperationException("LockResource failed");
            }

            var bytes = new byte[size];
            Marshal.Copy(ptr, bytes, 0, (int)size);
            return bytes;
        }

        [DllImport("kernel32.dll", EntryPoint = "LoadLibraryExW", CharSet = CharSet.Unicode, SetLastError = true)]
        internal static extern IntPtr LoadLibraryExW(string lpLibFileName, IntPtr hFile, uint dwFlags);

        [DllImport("kernel32.dll", EntryPoint = "FindResourceW", CharSet = CharSet.Unicode, SetLastError = true)]
        private static extern IntPtr FindResourceW(IntPtr hModule, IntPtr lpName, IntPtr lpType);

        [DllImport("kernel32.dll", EntryPoint = "LoadResource", SetLastError = true)]
        private static extern IntPtr LoadResourceHandle(IntPtr hModule, IntPtr hResInfo);

        [DllImport("kernel32.dll", EntryPoint = "LockResource")]
        private static extern IntPtr LockResource(IntPtr hResData);

        [DllImport("kernel32.dll", EntryPoint = "SizeofResource", SetLastError = true)]
        private static extern uint SizeofResource(IntPtr hModule, IntPtr hResInfo);

        [DllImport("kernel32.dll", EntryPoint = "EnumResourceTypesW", CharSet = CharSet.Unicode, SetLastError = true)]
        [return: MarshalAs(UnmanagedType.Bool)]
        private static extern bool EnumResourceTypesW(IntPtr hModule, EnumResTypeProc lpEnumFunc, IntPtr lParam);

        [DllImport("kernel32.dll", EntryPoint = "EnumResourceNamesW", CharSet = CharSet.Unicode, SetLastError = true)]
        [return: MarshalAs(UnmanagedType.Bool)]
        private static extern bool EnumResourceNamesW(IntPtr hModule, IntPtr lpType, EnumResNameProc lpEnumFunc,
            IntPtr lParam);

        [DllImport("kernel32.dll", SetLastError = true)]
        [return: MarshalAs(UnmanagedType.Bool)]
        private static extern bool FreeLibrary(IntPtr hModule);

        [UnmanagedFunctionPointer(CallingConvention.StdCall, CharSet = CharSet.Unicode)]
        private delegate bool EnumResTypeProc(IntPtr hModule, IntPtr lpType, IntPtr lParam);

        [UnmanagedFunctionPointer(CallingConvention.StdCall, CharSet = CharSet.Unicode)]
        private delegate bool EnumResNameProc(IntPtr hModule, IntPtr lpType, IntPtr lpName, IntPtr lParam);
    }
}
