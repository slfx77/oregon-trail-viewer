// Source-only probes for OtLoadIndexedBitmapFromResource @ 0x0040b870.
//
// Define OTWIN_ENABLE_LOAD_INDEXED_BITMAP_FROM_RESOURCE_20260605_RECCMP_WIP
// for focused local measurements. This TU is default-disabled so normal match
// builds are not perturbed.

#if defined(OTWIN_ENABLE_LOAD_INDEXED_BITMAP_FROM_RESOURCE_20260605_RECCMP_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HGLOBAL_0040b870_20260605;
typedef void* HMODULE_0040b870_20260605;
typedef void* HRSRC_0040b870_20260605;
typedef const void* LPCVOID_0040b870_20260605;

extern "C" HRSRC_0040b870_20260605 (__stdcall *PTR_FindResourceA_0040b870_20260605)(
    HMODULE_0040b870_20260605 module,
    LPCVOID_0040b870_20260605 resource_name,
    LPCVOID_0040b870_20260605 resource_type) = 0;
extern "C" HGLOBAL_0040b870_20260605 (__stdcall *PTR_LoadResource_0040b870_20260605)(
    HMODULE_0040b870_20260605 module,
    HRSRC_0040b870_20260605 resource_info) = 0;
extern "C" void* (__stdcall *PTR_LockResource_0040b870_20260605)(
    HGLOBAL_0040b870_20260605 resource) = 0;
extern "C" unsigned int (__stdcall *PTR_SizeofResource_0040b870_20260605)(
    HMODULE_0040b870_20260605 module,
    HRSRC_0040b870_20260605 resource_info) = 0;
extern "C" HGLOBAL_0040b870_20260605 (__stdcall *PTR_GlobalAlloc_0040b870_20260605)(
    unsigned int flags,
    unsigned int bytes) = 0;
extern "C" void* (__stdcall *PTR_GlobalLock_0040b870_20260605)(
    HGLOBAL_0040b870_20260605 memory) = 0;
extern "C" int (__stdcall *PTR_GlobalUnlock_0040b870_20260605)(
    HGLOBAL_0040b870_20260605 memory) = 0;
extern "C" HGLOBAL_0040b870_20260605 (__stdcall *PTR_GlobalFree_0040b870_20260605)(
    HGLOBAL_0040b870_20260605 memory) = 0;
extern "C" int (__stdcall *PTR_FreeResource_0040b870_20260605)(
    HGLOBAL_0040b870_20260605 resource) = 0;

extern "C" __declspec(dllimport) HRSRC_0040b870_20260605 __stdcall FindResourceA(
    HMODULE_0040b870_20260605 module,
    LPCVOID_0040b870_20260605 resource_name,
    LPCVOID_0040b870_20260605 resource_type);
extern "C" __declspec(dllimport) HGLOBAL_0040b870_20260605 __stdcall LoadResource(
    HMODULE_0040b870_20260605 module,
    HRSRC_0040b870_20260605 resource_info);
extern "C" __declspec(dllimport) void* __stdcall LockResource(
    HGLOBAL_0040b870_20260605 resource);
extern "C" __declspec(dllimport) unsigned int __stdcall SizeofResource(
    HMODULE_0040b870_20260605 module,
    HRSRC_0040b870_20260605 resource_info);
extern "C" __declspec(dllimport) HGLOBAL_0040b870_20260605 __stdcall GlobalAlloc(
    unsigned int flags,
    unsigned int bytes);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(
    HGLOBAL_0040b870_20260605 memory);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(
    HGLOBAL_0040b870_20260605 memory);
extern "C" __declspec(dllimport) HGLOBAL_0040b870_20260605 __stdcall GlobalFree(
    HGLOBAL_0040b870_20260605 memory);
extern "C" __declspec(dllimport) int __stdcall FreeResource(
    HGLOBAL_0040b870_20260605 resource);

#pragma comment(lib, "kernel32.lib")

extern "C" void* __cdecl memcpy(void* destination, const void* source, unsigned int bytes);
#pragma intrinsic(memcpy)

typedef HRSRC_0040b870_20260605 (__stdcall *FindResourceFn_0040b870_20260605)(
    HMODULE_0040b870_20260605,
    LPCVOID_0040b870_20260605,
    LPCVOID_0040b870_20260605);
typedef HGLOBAL_0040b870_20260605 (__stdcall *GlobalAllocFn_0040b870_20260605)(
    unsigned int,
    unsigned int);
typedef HGLOBAL_0040b870_20260605 (__stdcall *GlobalFreeFn_0040b870_20260605)(
    HGLOBAL_0040b870_20260605);

#pragma pack(push, 1)
struct BitmapInfoHeader_0040b870_20260605 {
    unsigned int size;
    int width;
    int height;
    unsigned short planes;
    unsigned short bit_count;
    unsigned int compression;
    unsigned int size_image;
    int x_pels_per_meter;
    int y_pels_per_meter;
    unsigned int colors_used;
    unsigned int colors_important;
};

struct PositionedBitmap_0040b870_20260605_ReccmpWip {
    HGLOBAL_0040b870_20260605 bitmap_info_handle;
    HGLOBAL_0040b870_20260605 indexed_pixels_handle;
    BitmapInfoHeader_0040b870_20260605* bitmap_info;
    unsigned char* indexed_pixels;
    short x;
    short y;
    short width;
    short height;
    int x_mirror;
    int y_mirror;
    int right;
    int bottom;

    int OtLoadIndexedBitmapFromResourcePointerControl_0040b870_20260605_ReccmpWip(
        HMODULE_0040b870_20260605 module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value);

    int OtLoadIndexedBitmapFromResourceDirectImport_0040b870_20260605_ReccmpWip(
        HMODULE_0040b870_20260605 module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value);

    int OtLoadIndexedBitmapFromResourceTailLabels_0040b870_20260605_ReccmpWip(
        HMODULE_0040b870_20260605 module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value);

    int OtLoadIndexedBitmapFromResourceDirectImportTailLabels_0040b870_20260605_ReccmpWip(
        HMODULE_0040b870_20260605 module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value);

    int OtLoadIndexedBitmapFromResourceDirectImportAutoRegs_0040b870_20260605_ReccmpWip(
        HMODULE_0040b870_20260605 module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value);

    int OtLoadIndexedBitmapFromResourceDirectImportParamWidth_0040b870_20260605_ReccmpWip(
        HMODULE_0040b870_20260605 module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

int PositionedBitmap_0040b870_20260605_ReccmpWip::
    OtLoadIndexedBitmapFromResourcePointerControl_0040b870_20260605_ReccmpWip(
        HMODULE_0040b870_20260605 module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value)
{
    register short width_word = width_value;

    if (width_word != 0) {
        register short height_word = height_value;
        if (height_word == 0) {
            goto keep_existing_geometry;
        }

        int x_int = x_value;
        this->x = x_value;
        this->x_mirror = x_int;

        int y_int = y_value;
        this->y = y_value;
        this->y_mirror = y_int;

        int right_value = width_word + x_int;
        this->width = width_word;
        this->height = height_word;
        this->right = right_value;
        this->bottom = height_word + y_int;
    }

keep_existing_geometry:
    if (this->bitmap_info_handle != 0) {
        PTR_GlobalUnlock_0040b870_20260605(this->bitmap_info_handle);
        register GlobalFreeFn_0040b870_20260605 free_memory =
            PTR_GlobalFree_0040b870_20260605;
        free_memory(this->bitmap_info_handle);
        this->bitmap_info_handle = 0;
    }

    if (this->indexed_pixels_handle != 0) {
        PTR_FreeResource_0040b870_20260605(this->indexed_pixels_handle);
        this->indexed_pixels_handle = 0;
    }

    GlobalAllocFn_0040b870_20260605 allocate_memory =
        PTR_GlobalAlloc_0040b870_20260605;
    this->bitmap_info_handle = allocate_memory(0, 0x228);
    if (this->bitmap_info_handle == 0) {
        return 0;
    }

    this->bitmap_info =
        (BitmapInfoHeader_0040b870_20260605*)PTR_GlobalLock_0040b870_20260605(
            this->bitmap_info_handle);
    this->bitmap_info->size = 0x28;
    this->bitmap_info->planes = 1;
    this->bitmap_info->bit_count = 8;
    this->bitmap_info->width = this->width;
    this->bitmap_info->height = this->height;
    this->bitmap_info->compression = 0;
    this->bitmap_info->size_image = 0;
    this->bitmap_info->x_pels_per_meter = 0;
    this->bitmap_info->y_pels_per_meter = 0;
    this->bitmap_info->colors_important = 0;
    this->bitmap_info->colors_used = 0;

    short palette_index = 0;
    short* palette_cursor =
        (short*)((char*)this->bitmap_info + this->bitmap_info->size);
    do {
        *palette_cursor = palette_index;
        ++palette_cursor;
        ++palette_index;
    } while (palette_index < 0x100);

    if (bitmap_resource_id == 0) {
        return 0;
    }

    register FindResourceFn_0040b870_20260605 find_resource =
        PTR_FindResourceA_0040b870_20260605;
    register HMODULE_0040b870_20260605 module_register = module;
    register HRSRC_0040b870_20260605 resource_info = find_resource(
        module_register,
        (LPCVOID_0040b870_20260605)(unsigned int)bitmap_resource_id,
        (LPCVOID_0040b870_20260605)0x000a);
    this->indexed_pixels_handle =
        PTR_LoadResource_0040b870_20260605(module_register, resource_info);
    if (this->indexed_pixels_handle == 0) {
        return 0;
    }

    this->indexed_pixels =
        (unsigned char*)PTR_LockResource_0040b870_20260605(this->indexed_pixels_handle);
    if (this->indexed_pixels == 0) {
        return 0;
    }

    unsigned int resource_bytes =
        PTR_SizeofResource_0040b870_20260605(module_register, resource_info);
    HGLOBAL_0040b870_20260605 owned_pixels_handle =
        allocate_memory(0, resource_bytes);
    void* owned_pixels = PTR_GlobalLock_0040b870_20260605(owned_pixels_handle);
    memcpy(owned_pixels, this->indexed_pixels, resource_bytes);
    this->indexed_pixels = (unsigned char*)owned_pixels;
    PTR_FreeResource_0040b870_20260605(this->indexed_pixels_handle);
    this->indexed_pixels_handle = owned_pixels_handle;
    return 1;
}

int PositionedBitmap_0040b870_20260605_ReccmpWip::
    OtLoadIndexedBitmapFromResourceDirectImport_0040b870_20260605_ReccmpWip(
        HMODULE_0040b870_20260605 module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value)
{
    register short width_word = width_value;

    if (width_word != 0) {
        register short height_word = height_value;
        if (height_word == 0) {
            goto keep_existing_geometry;
        }

        int x_int = x_value;
        this->x = x_value;
        this->x_mirror = x_int;

        int y_int = y_value;
        this->y = y_value;
        this->y_mirror = y_int;

        int right_value = width_word + x_int;
        this->width = width_word;
        this->height = height_word;
        this->right = right_value;
        this->bottom = height_word + y_int;
    }

keep_existing_geometry:
    if (this->bitmap_info_handle != 0) {
        GlobalUnlock(this->bitmap_info_handle);
        GlobalFree(this->bitmap_info_handle);
        this->bitmap_info_handle = 0;
    }

    if (this->indexed_pixels_handle != 0) {
        FreeResource(this->indexed_pixels_handle);
        this->indexed_pixels_handle = 0;
    }

    this->bitmap_info_handle = GlobalAlloc(0, 0x228);
    if (this->bitmap_info_handle == 0) {
        return 0;
    }

    this->bitmap_info =
        (BitmapInfoHeader_0040b870_20260605*)GlobalLock(this->bitmap_info_handle);
    this->bitmap_info->size = 0x28;
    this->bitmap_info->planes = 1;
    this->bitmap_info->bit_count = 8;
    this->bitmap_info->width = this->width;
    this->bitmap_info->height = this->height;
    this->bitmap_info->compression = 0;
    this->bitmap_info->size_image = 0;
    this->bitmap_info->x_pels_per_meter = 0;
    this->bitmap_info->y_pels_per_meter = 0;
    this->bitmap_info->colors_important = 0;
    this->bitmap_info->colors_used = 0;

    short palette_index = 0;
    short* palette_cursor =
        (short*)((char*)this->bitmap_info + this->bitmap_info->size);
    do {
        *palette_cursor = palette_index;
        ++palette_cursor;
        ++palette_index;
    } while (palette_index < 0x100);

    if (bitmap_resource_id == 0) {
        return 0;
    }

    register HMODULE_0040b870_20260605 module_register = module;
    register HRSRC_0040b870_20260605 resource_info = FindResourceA(
        module_register,
        (LPCVOID_0040b870_20260605)(unsigned int)bitmap_resource_id,
        (LPCVOID_0040b870_20260605)0x000a);
    this->indexed_pixels_handle = LoadResource(module_register, resource_info);
    if (this->indexed_pixels_handle == 0) {
        return 0;
    }

    this->indexed_pixels =
        (unsigned char*)LockResource(this->indexed_pixels_handle);
    if (this->indexed_pixels == 0) {
        return 0;
    }

    unsigned int resource_bytes = SizeofResource(module_register, resource_info);
    HGLOBAL_0040b870_20260605 owned_pixels_handle =
        GlobalAlloc(0, resource_bytes);
    void* owned_pixels = GlobalLock(owned_pixels_handle);
    memcpy(owned_pixels, this->indexed_pixels, resource_bytes);
    this->indexed_pixels = (unsigned char*)owned_pixels;
    FreeResource(this->indexed_pixels_handle);
    this->indexed_pixels_handle = owned_pixels_handle;
    return 1;
}

int PositionedBitmap_0040b870_20260605_ReccmpWip::
    OtLoadIndexedBitmapFromResourceTailLabels_0040b870_20260605_ReccmpWip(
        HMODULE_0040b870_20260605 module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value)
{
    register short width_word = width_value;
    HGLOBAL_0040b870_20260605 owned_pixels_handle;
    void* owned_pixels;
    unsigned int resource_bytes;
    HRSRC_0040b870_20260605 resource_info;
    HMODULE_0040b870_20260605 module_register;
    GlobalAllocFn_0040b870_20260605 allocate_memory;

    if (width_word != 0) {
        register short height_word = height_value;
        if (height_word == 0) {
            goto keep_existing_geometry;
        }

        int x_int = x_value;
        this->x = x_value;
        this->x_mirror = x_int;

        int y_int = y_value;
        this->y = y_value;
        this->y_mirror = y_int;

        int right_value = width_word + x_int;
        this->width = width_word;
        this->height = height_word;
        this->right = right_value;
        this->bottom = height_word + y_int;
    }

keep_existing_geometry:
    if (this->bitmap_info_handle != 0) {
        PTR_GlobalUnlock_0040b870_20260605(this->bitmap_info_handle);
        PTR_GlobalFree_0040b870_20260605(this->bitmap_info_handle);
        this->bitmap_info_handle = 0;
    }

    if (this->indexed_pixels_handle != 0) {
        PTR_FreeResource_0040b870_20260605(this->indexed_pixels_handle);
        this->indexed_pixels_handle = 0;
    }

    allocate_memory = PTR_GlobalAlloc_0040b870_20260605;
    this->bitmap_info_handle = allocate_memory(0, 0x228);
    if (this->bitmap_info_handle == 0) {
        return 0;
    }

    this->bitmap_info =
        (BitmapInfoHeader_0040b870_20260605*)PTR_GlobalLock_0040b870_20260605(
            this->bitmap_info_handle);
    this->bitmap_info->size = 0x28;
    this->bitmap_info->planes = 1;
    this->bitmap_info->bit_count = 8;
    this->bitmap_info->width = this->width;
    this->bitmap_info->height = this->height;
    this->bitmap_info->compression = 0;
    this->bitmap_info->size_image = 0;
    this->bitmap_info->x_pels_per_meter = 0;
    this->bitmap_info->y_pels_per_meter = 0;
    this->bitmap_info->colors_important = 0;
    this->bitmap_info->colors_used = 0;

    short palette_index = 0;
    short* palette_cursor =
        (short*)((char*)this->bitmap_info + this->bitmap_info->size);
    do {
        *palette_cursor = palette_index;
        ++palette_cursor;
        ++palette_index;
    } while (palette_index < 0x100);

    if (bitmap_resource_id == 0) {
        goto fail;
    }

    module_register = module;
    resource_info = PTR_FindResourceA_0040b870_20260605(
        module_register,
        (LPCVOID_0040b870_20260605)(unsigned int)bitmap_resource_id,
        (LPCVOID_0040b870_20260605)0x000a);
    this->indexed_pixels_handle =
        PTR_LoadResource_0040b870_20260605(module_register, resource_info);
    if (this->indexed_pixels_handle == 0) {
        goto fail;
    }

    this->indexed_pixels =
        (unsigned char*)PTR_LockResource_0040b870_20260605(this->indexed_pixels_handle);
    if (this->indexed_pixels == 0) {
        goto fail;
    }

    resource_bytes =
        PTR_SizeofResource_0040b870_20260605(module_register, resource_info);
    owned_pixels_handle = allocate_memory(0, resource_bytes);
    owned_pixels = PTR_GlobalLock_0040b870_20260605(owned_pixels_handle);
    memcpy(owned_pixels, this->indexed_pixels, resource_bytes);
    this->indexed_pixels = (unsigned char*)owned_pixels;
    PTR_FreeResource_0040b870_20260605(this->indexed_pixels_handle);
    this->indexed_pixels_handle = owned_pixels_handle;
    return 1;

fail:
    return 0;
}

int PositionedBitmap_0040b870_20260605_ReccmpWip::
    OtLoadIndexedBitmapFromResourceDirectImportTailLabels_0040b870_20260605_ReccmpWip(
        HMODULE_0040b870_20260605 module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value)
{
    register short width_word = width_value;
    register HMODULE_0040b870_20260605 module_register;
    register HRSRC_0040b870_20260605 resource_info;
    HGLOBAL_0040b870_20260605 owned_pixels_handle;
    void* owned_pixels;
    unsigned int resource_bytes;
    short palette_index;
    short* palette_cursor;

    if (width_word != 0) {
        register short height_word = height_value;
        if (height_word == 0) {
            goto keep_existing_geometry;
        }

        int x_int = x_value;
        this->x = x_value;
        this->x_mirror = x_int;

        int y_int = y_value;
        this->y = y_value;
        this->y_mirror = y_int;

        int right_value = width_word + x_int;
        this->width = width_word;
        this->height = height_word;
        this->right = right_value;
        this->bottom = height_word + y_int;
    }

keep_existing_geometry:
    if (this->bitmap_info_handle != 0) {
        GlobalUnlock(this->bitmap_info_handle);
        GlobalFree(this->bitmap_info_handle);
        this->bitmap_info_handle = 0;
    }

    if (this->indexed_pixels_handle != 0) {
        FreeResource(this->indexed_pixels_handle);
        this->indexed_pixels_handle = 0;
    }

    this->bitmap_info_handle = GlobalAlloc(0, 0x228);
    if (this->bitmap_info_handle == 0) {
        return 0;
    }

    this->bitmap_info =
        (BitmapInfoHeader_0040b870_20260605*)GlobalLock(this->bitmap_info_handle);
    this->bitmap_info->size = 0x28;
    this->bitmap_info->planes = 1;
    this->bitmap_info->bit_count = 8;
    this->bitmap_info->width = this->width;
    this->bitmap_info->height = this->height;
    this->bitmap_info->compression = 0;
    this->bitmap_info->size_image = 0;
    this->bitmap_info->x_pels_per_meter = 0;
    this->bitmap_info->y_pels_per_meter = 0;
    this->bitmap_info->colors_important = 0;
    this->bitmap_info->colors_used = 0;

    palette_index = 0;
    palette_cursor = (short*)((char*)this->bitmap_info + this->bitmap_info->size);
    do {
        *palette_cursor = palette_index;
        ++palette_cursor;
        ++palette_index;
    } while (palette_index < 0x100);

    if (bitmap_resource_id == 0) {
        return 0;
    }

    module_register = module;
    resource_info = FindResourceA(
        module_register,
        (LPCVOID_0040b870_20260605)(unsigned int)bitmap_resource_id,
        (LPCVOID_0040b870_20260605)0x000a);
    this->indexed_pixels_handle = LoadResource(module_register, resource_info);
    if (this->indexed_pixels_handle == 0) {
        goto load_resource_failed;
    }

    this->indexed_pixels =
        (unsigned char*)LockResource(this->indexed_pixels_handle);
    if (this->indexed_pixels == 0) {
        goto lock_resource_failed;
    }

    resource_bytes = SizeofResource(module_register, resource_info);
    owned_pixels_handle = GlobalAlloc(0, resource_bytes);
    owned_pixels = GlobalLock(owned_pixels_handle);
    memcpy(owned_pixels, this->indexed_pixels, resource_bytes);
    this->indexed_pixels = (unsigned char*)owned_pixels;
    FreeResource(this->indexed_pixels_handle);
    this->indexed_pixels_handle = owned_pixels_handle;
    return 1;

lock_resource_failed:
    return 0;

load_resource_failed:
    return 0;
}

int PositionedBitmap_0040b870_20260605_ReccmpWip::
    OtLoadIndexedBitmapFromResourceDirectImportAutoRegs_0040b870_20260605_ReccmpWip(
        HMODULE_0040b870_20260605 module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value)
{
    short width_word = width_value;

    if (width_word != 0) {
        short height_word = height_value;
        if (height_word == 0) {
            goto keep_existing_geometry;
        }

        int x_int = x_value;
        this->x = x_value;
        this->x_mirror = x_int;

        int y_int = y_value;
        this->y = y_value;
        this->y_mirror = y_int;

        int right_value = width_word + x_int;
        this->width = width_word;
        this->height = height_word;
        this->right = right_value;
        this->bottom = height_word + y_int;
    }

keep_existing_geometry:
    if (this->bitmap_info_handle != 0) {
        GlobalUnlock(this->bitmap_info_handle);
        GlobalFree(this->bitmap_info_handle);
        this->bitmap_info_handle = 0;
    }

    if (this->indexed_pixels_handle != 0) {
        FreeResource(this->indexed_pixels_handle);
        this->indexed_pixels_handle = 0;
    }

    this->bitmap_info_handle = GlobalAlloc(0, 0x228);
    if (this->bitmap_info_handle == 0) {
        return 0;
    }

    this->bitmap_info =
        (BitmapInfoHeader_0040b870_20260605*)GlobalLock(this->bitmap_info_handle);
    this->bitmap_info->size = 0x28;
    this->bitmap_info->planes = 1;
    this->bitmap_info->bit_count = 8;
    this->bitmap_info->width = this->width;
    this->bitmap_info->height = this->height;
    this->bitmap_info->compression = 0;
    this->bitmap_info->size_image = 0;
    this->bitmap_info->x_pels_per_meter = 0;
    this->bitmap_info->y_pels_per_meter = 0;
    this->bitmap_info->colors_important = 0;
    this->bitmap_info->colors_used = 0;

    short palette_index = 0;
    short* palette_cursor =
        (short*)((char*)this->bitmap_info + this->bitmap_info->size);
    do {
        *palette_cursor = palette_index;
        ++palette_cursor;
        ++palette_index;
    } while (palette_index < 0x100);

    if (bitmap_resource_id == 0) {
        return 0;
    }

    HMODULE_0040b870_20260605 module_register = module;
    HRSRC_0040b870_20260605 resource_info = FindResourceA(
        module_register,
        (LPCVOID_0040b870_20260605)(unsigned int)bitmap_resource_id,
        (LPCVOID_0040b870_20260605)0x000a);
    this->indexed_pixels_handle = LoadResource(module_register, resource_info);
    if (this->indexed_pixels_handle == 0) {
        return 0;
    }

    this->indexed_pixels =
        (unsigned char*)LockResource(this->indexed_pixels_handle);
    if (this->indexed_pixels == 0) {
        return 0;
    }

    unsigned int resource_bytes = SizeofResource(module_register, resource_info);
    HGLOBAL_0040b870_20260605 owned_pixels_handle =
        GlobalAlloc(0, resource_bytes);
    void* owned_pixels = GlobalLock(owned_pixels_handle);
    memcpy(owned_pixels, this->indexed_pixels, resource_bytes);
    this->indexed_pixels = (unsigned char*)owned_pixels;
    FreeResource(this->indexed_pixels_handle);
    this->indexed_pixels_handle = owned_pixels_handle;
    return 1;
}

int PositionedBitmap_0040b870_20260605_ReccmpWip::
    OtLoadIndexedBitmapFromResourceDirectImportParamWidth_0040b870_20260605_ReccmpWip(
        HMODULE_0040b870_20260605 module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value)
{
    if (width_value != 0) {
        register short height_word = height_value;
        if (height_word == 0) {
            goto keep_existing_geometry;
        }

        int x_int = x_value;
        this->x = x_value;
        this->x_mirror = x_int;

        int y_int = y_value;
        this->y = y_value;
        this->y_mirror = y_int;

        int right_value = width_value + x_int;
        this->width = width_value;
        this->height = height_word;
        this->right = right_value;
        this->bottom = height_word + y_int;
    }

keep_existing_geometry:
    if (this->bitmap_info_handle != 0) {
        GlobalUnlock(this->bitmap_info_handle);
        GlobalFree(this->bitmap_info_handle);
        this->bitmap_info_handle = 0;
    }

    if (this->indexed_pixels_handle != 0) {
        FreeResource(this->indexed_pixels_handle);
        this->indexed_pixels_handle = 0;
    }

    this->bitmap_info_handle = GlobalAlloc(0, 0x228);
    if (this->bitmap_info_handle == 0) {
        return 0;
    }

    this->bitmap_info =
        (BitmapInfoHeader_0040b870_20260605*)GlobalLock(this->bitmap_info_handle);
    this->bitmap_info->size = 0x28;
    this->bitmap_info->planes = 1;
    this->bitmap_info->bit_count = 8;
    this->bitmap_info->width = this->width;
    this->bitmap_info->height = this->height;
    this->bitmap_info->compression = 0;
    this->bitmap_info->size_image = 0;
    this->bitmap_info->x_pels_per_meter = 0;
    this->bitmap_info->y_pels_per_meter = 0;
    this->bitmap_info->colors_important = 0;
    this->bitmap_info->colors_used = 0;

    short palette_index = 0;
    short* palette_cursor =
        (short*)((char*)this->bitmap_info + this->bitmap_info->size);
    do {
        *palette_cursor = palette_index;
        ++palette_cursor;
        ++palette_index;
    } while (palette_index < 0x100);

    if (bitmap_resource_id == 0) {
        return 0;
    }

    register HMODULE_0040b870_20260605 module_register = module;
    register HRSRC_0040b870_20260605 resource_info = FindResourceA(
        module_register,
        (LPCVOID_0040b870_20260605)(unsigned int)bitmap_resource_id,
        (LPCVOID_0040b870_20260605)0x000a);
    this->indexed_pixels_handle = LoadResource(module_register, resource_info);
    if (this->indexed_pixels_handle == 0) {
        return 0;
    }

    this->indexed_pixels =
        (unsigned char*)LockResource(this->indexed_pixels_handle);
    if (this->indexed_pixels == 0) {
        return 0;
    }

    unsigned int resource_bytes = SizeofResource(module_register, resource_info);
    HGLOBAL_0040b870_20260605 owned_pixels_handle =
        GlobalAlloc(0, resource_bytes);
    void* owned_pixels = GlobalLock(owned_pixels_handle);
    memcpy(owned_pixels, this->indexed_pixels, resource_bytes);
    this->indexed_pixels = (unsigned char*)owned_pixels;
    FreeResource(this->indexed_pixels_handle);
    this->indexed_pixels_handle = owned_pixels_handle;
    return 1;
}

#pragma optimize("", on)

#endif
