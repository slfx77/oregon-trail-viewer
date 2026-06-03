// Isolated source-only WIP for OtLoadIndexedBitmapFromResource @ 0x0040b870.
//
// Default-disabled while source shaping is in progress. Build with
// /DOTWIN_ENABLE_LOAD_INDEXED_BITMAP_FROM_RESOURCE_20260603B_WIP=1 for focused
// byte comparison.

#if defined(OTWIN_ENABLE_LOAD_INDEXED_BITMAP_FROM_RESOURCE_20260603B_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef void* HGLOBAL_0040b870b;
typedef void* HMODULE_0040b870b;
typedef void* HRSRC_0040b870b;
typedef const void* LPCVOID_0040b870b;

extern "C" HRSRC_0040b870b (__stdcall *PTR_FindResourceA_0040b870b)(
    HMODULE_0040b870b module,
    LPCVOID_0040b870b resource_name,
    LPCVOID_0040b870b resource_type) = 0;
extern "C" HGLOBAL_0040b870b (__stdcall *PTR_LoadResource_0040b870b)(
    HMODULE_0040b870b module,
    HRSRC_0040b870b resource_info) = 0;
extern "C" void* (__stdcall *PTR_LockResource_0040b870b)(
    HGLOBAL_0040b870b resource) = 0;
extern "C" unsigned int (__stdcall *PTR_SizeofResource_0040b870b)(
    HMODULE_0040b870b module,
    HRSRC_0040b870b resource_info) = 0;
extern "C" HGLOBAL_0040b870b (__stdcall *PTR_GlobalAlloc_0040b870b)(
    unsigned int flags,
    unsigned int bytes) = 0;
extern "C" void* (__stdcall *PTR_GlobalLock_0040b870b)(
    HGLOBAL_0040b870b memory) = 0;
extern "C" int (__stdcall *PTR_GlobalUnlock_0040b870b)(
    HGLOBAL_0040b870b memory) = 0;
extern "C" HGLOBAL_0040b870b (__stdcall *PTR_GlobalFree_0040b870b)(
    HGLOBAL_0040b870b memory) = 0;
extern "C" int (__stdcall *PTR_FreeResource_0040b870b)(
    HGLOBAL_0040b870b resource) = 0;

extern "C" void* __cdecl memcpy(void* destination, const void* source, unsigned int bytes);

#pragma intrinsic(memcpy)

#pragma pack(push, 1)
struct BitmapInfoHeader_0040b870b {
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

struct PositionedBitmap_0040b870b_20260603 {
    HGLOBAL_0040b870b bitmap_info_handle;
    HGLOBAL_0040b870b indexed_pixels_handle;
    BitmapInfoHeader_0040b870b* bitmap_info;
    unsigned char* indexed_pixels;
    short x;
    short y;
    short width;
    short height;
    int x_mirror;
    int y_mirror;
    int right;
    int bottom;

    int OtLoadIndexedBitmapFromResource_20260603b_Wip(
        HMODULE_0040b870b module,
        unsigned short bitmap_resource_id,
        short x_value,
        short y_value,
        short width_value,
        short height_value);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

int PositionedBitmap_0040b870b_20260603::
    OtLoadIndexedBitmapFromResource_20260603b_Wip(
        HMODULE_0040b870b module,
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
        PTR_GlobalUnlock_0040b870b(this->bitmap_info_handle);
        register HGLOBAL_0040b870b (__stdcall *free_memory)(HGLOBAL_0040b870b) =
            PTR_GlobalFree_0040b870b;
        free_memory(this->bitmap_info_handle);
        this->bitmap_info_handle = 0;
    }

    if (this->indexed_pixels_handle != 0) {
        PTR_FreeResource_0040b870b(this->indexed_pixels_handle);
        this->indexed_pixels_handle = 0;
    }

    HGLOBAL_0040b870b (__stdcall *allocate_memory)(
        unsigned int,
        unsigned int) = PTR_GlobalAlloc_0040b870b;
    this->bitmap_info_handle = allocate_memory(0, 0x228);
    if (this->bitmap_info_handle == 0) {
        return 0;
    }

    this->bitmap_info =
        (BitmapInfoHeader_0040b870b*)PTR_GlobalLock_0040b870b(this->bitmap_info_handle);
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

    register HRSRC_0040b870b (__stdcall *find_resource)(
        HMODULE_0040b870b,
        LPCVOID_0040b870b,
        LPCVOID_0040b870b) = PTR_FindResourceA_0040b870b;
    register HMODULE_0040b870b module_register = module;
    register HRSRC_0040b870b resource_info = find_resource(
        module_register,
        (LPCVOID_0040b870b)(unsigned int)bitmap_resource_id,
        (LPCVOID_0040b870b)0x000a);
    this->indexed_pixels_handle = PTR_LoadResource_0040b870b(module_register, resource_info);
    if (this->indexed_pixels_handle == 0) {
        return 0;
    }

    this->indexed_pixels =
        (unsigned char*)PTR_LockResource_0040b870b(this->indexed_pixels_handle);
    if (this->indexed_pixels == 0) {
        return 0;
    }

    unsigned int resource_bytes = PTR_SizeofResource_0040b870b(module_register, resource_info);
    HGLOBAL_0040b870b owned_pixels_handle =
        allocate_memory(0, resource_bytes);
    void* owned_pixels = PTR_GlobalLock_0040b870b(owned_pixels_handle);
    memcpy(owned_pixels, this->indexed_pixels, resource_bytes);
    this->indexed_pixels = (unsigned char*)owned_pixels;
    PTR_FreeResource_0040b870b(this->indexed_pixels_handle);
    this->indexed_pixels_handle = owned_pixels_handle;
    return 1;
}

#pragma optimize("", on)

#endif
