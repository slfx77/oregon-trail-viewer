// Semantic recovery candidate for river sprite-layer resource initialization.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

extern "C" void* (__stdcall *PTR_FindResourceA_00428d70)(
    void* module,
    const void* name,
    const void* type) = 0;
extern "C" void* (__stdcall *PTR_LoadResource_00428d70)(
    void* module,
    void* resource_info) = 0;
extern "C" void* (__stdcall *PTR_LockResource_00428d70)(
    void* resource_data) = 0;

#pragma pack(push, 1)
struct RiverSpriteLayer_00428d70 {
    char reserved_00[4];
    volatile int active_state;
    volatile void* resource_bits;
    volatile short field_0c;
    volatile short source_y;
    volatile short mode_or_frame;
    char reserved_12[8];
    volatile short source_x;
    volatile short field_1c;
    char reserved_1e[0x0a];
    volatile short clip_x;
    volatile short clip_y;
    volatile short width;
    volatile short height;
    char reserved_30[6];
    volatile short field_36;

    void OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
};

#pragma pack(pop)

void RiverSpriteLayer_00428d70::OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp()
{
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" int __stdcall OtInitRiverSpriteLayerFromResource_00428d70_RealCpp(
    void* module,
    const void* resource_name,
    RiverSpriteLayer_00428d70* sprite,
    void** resource_handle,
    void*,
    volatile int width,
    volatile int height,
    volatile int clip_x,
    volatile int clip_y,
    volatile int source_y,
    volatile int field_1c)
{
    register void* module_handle = module;
    void* resource_info =
        PTR_FindResourceA_00428d70(module_handle, resource_name, (const void*)10);
    register void* resource_data =
        PTR_LoadResource_00428d70(module_handle, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    register void* bits = PTR_LockResource_00428d70(resource_data);
    register RiverSpriteLayer_00428d70* layer = sprite;
    register int zero = 0;

    layer->field_36 = (short)zero;
    layer->height = (short)height;
    layer->resource_bits = bits;
    layer->field_0c = (short)zero;
    layer->width = (short)width;
    layer->field_1c = (short)field_1c;
    layer->source_y = (short)source_y;
    layer->clip_x = (short)clip_x;
    register volatile int* clip_y_slot = &clip_y;
    register int clip_y_value = *clip_y_slot;
    layer->active_state = 1;
    layer->mode_or_frame = 0x17;
    layer->clip_y = (short)clip_y_value;
    layer->source_x = (short)zero;
    layer->OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
    return 1;
}

extern "C" int __stdcall OtInitRiverSpriteLayerFromResourceAlt1_00428d70_RealCpp(
    void* module,
    const void* resource_name,
    RiverSpriteLayer_00428d70* sprite,
    void** resource_handle,
    void*,
    volatile int width,
    volatile int height,
    volatile int clip_x,
    int clip_y,
    volatile int source_y,
    volatile int field_1c)
{
    register void* module_handle = module;
    void* resource_info =
        PTR_FindResourceA_00428d70(module_handle, resource_name, (const void*)10);
    register void* resource_data =
        PTR_LoadResource_00428d70(module_handle, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    register void* bits = PTR_LockResource_00428d70(resource_data);
    register RiverSpriteLayer_00428d70* layer = sprite;
    register int zero = 0;

    layer->field_36 = (short)zero;
    layer->height = (short)height;
    layer->resource_bits = bits;
    layer->field_0c = (short)zero;
    layer->width = (short)width;
    layer->field_1c = (short)field_1c;
    layer->source_y = (short)source_y;
    register int clip_x_value = clip_x;
    layer->clip_x = (short)clip_x_value;
    register int clip_y_value = clip_y;
    layer->active_state = 1;
    layer->mode_or_frame = 0x17;
    layer->clip_y = (short)clip_y_value;
    layer->source_x = (short)zero;
    layer->OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
    return 1;
}

extern "C" int __stdcall OtInitRiverSpriteLayerFromResourceAlt2_00428d70_RealCpp(
    void* module,
    const void* resource_name,
    RiverSpriteLayer_00428d70* sprite,
    void** resource_handle,
    void*,
    volatile int width,
    volatile int height,
    volatile int clip_x,
    int clip_y,
    volatile int source_y,
    volatile int field_1c)
{
    register void* module_handle = module;
    void* resource_info =
        PTR_FindResourceA_00428d70(module_handle, resource_name, (const void*)10);
    register void* resource_data =
        PTR_LoadResource_00428d70(module_handle, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    register void* bits = PTR_LockResource_00428d70(resource_data);
    register RiverSpriteLayer_00428d70* layer = sprite;
    register int zero = 0;

    layer->field_36 = (short)zero;
    layer->height = (short)height;
    layer->resource_bits = bits;
    layer->field_0c = (short)zero;
    layer->width = (short)width;
    layer->field_1c = (short)field_1c;
    layer->source_y = (short)source_y;
    layer->clip_x = (short)clip_x;
    layer->active_state = 1;
    layer->mode_or_frame = 0x17;
    layer->clip_y = (short)clip_y;
    layer->source_x = (short)zero;
    layer->OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
    return 1;
}

extern "C" int __stdcall OtInitRiverSpriteLayerFromResourceAlt3_00428d70_RealCpp(
    void* module,
    const void* resource_name,
    RiverSpriteLayer_00428d70* sprite,
    void** resource_handle,
    void*,
    volatile int width,
    volatile int height,
    volatile int clip_x,
    int clip_y,
    volatile int source_y,
    volatile int field_1c)
{
    register void* module_handle = module;
    void* resource_info =
        PTR_FindResourceA_00428d70(module_handle, resource_name, (const void*)10);
    register void* resource_data =
        PTR_LoadResource_00428d70(module_handle, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    register void* bits = PTR_LockResource_00428d70(resource_data);
    register RiverSpriteLayer_00428d70* layer = sprite;
    register int zero = 0;

    layer->field_36 = (short)zero;
    layer->height = (short)height;
    layer->resource_bits = bits;
    layer->field_0c = (short)zero;
    layer->width = (short)width;
    layer->field_1c = (short)field_1c;
    layer->source_y = (short)source_y;

    layer->clip_x = (short)clip_x;
    layer->active_state = 1;
    layer->mode_or_frame = 0x17;
    layer->clip_y = (short)clip_y;
    layer->source_x = (short)zero;

    layer->OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
    return 1;
}

extern "C" int __stdcall OtInitRiverSpriteLayerFromResourceAlt4_00428d70_RealCpp(
    void* module,
    const void* resource_name,
    RiverSpriteLayer_00428d70* sprite,
    void** resource_handle,
    void*,
    volatile int width,
    volatile int height,
    volatile int clip_x,
    int clip_y,
    volatile int source_y,
    volatile int field_1c)
{
    register void* module_handle = module;
    void* resource_info =
        PTR_FindResourceA_00428d70(module_handle, resource_name, (const void*)10);
    register void* resource_data =
        PTR_LoadResource_00428d70(module_handle, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    register void* bits = PTR_LockResource_00428d70(resource_data);
    register RiverSpriteLayer_00428d70* layer = sprite;
    register int zero = 0;

    layer->field_36 = (short)zero;
    layer->height = (short)height;
    layer->resource_bits = bits;
    layer->field_0c = (short)zero;
    layer->width = (short)width;

    __asm {
        mov esi, dword ptr [esp+30h]
        mov word ptr [ecx+1Ch], si
        mov eax, dword ptr [esp+2Ch]
        mov word ptr [ecx+0Eh], ax
        mov esi, dword ptr [esp+24h]
        mov word ptr [ecx+28h], si
        mov eax, dword ptr [esp+28h]
        mov dword ptr [ecx+4], 1
        mov word ptr [ecx+10h], 17h
        mov word ptr [ecx+2Ah], ax
        mov word ptr [ecx+1Ah], dx
    }

    layer->OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
    return 1;
}

extern "C" int __stdcall OtInitRiverSpriteLayerFromResourceAlt5_00428d70_RealCpp(
    void* module,
    const void* resource_name,
    RiverSpriteLayer_00428d70* sprite,
    void** resource_handle,
    void*,
    volatile int width,
    volatile int height,
    volatile int clip_x,
    volatile int clip_y,
    volatile int source_y,
    volatile int field_1c)
{
    register void* module_handle = module;
    void* resource_info =
        PTR_FindResourceA_00428d70(module_handle, resource_name, (const void*)10);
    register void* resource_data =
        PTR_LoadResource_00428d70(module_handle, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    register void* bits = PTR_LockResource_00428d70(resource_data);
    register RiverSpriteLayer_00428d70* layer = sprite;
    register int zero = 0;

    layer->field_36 = (short)zero;
    layer->height = (short)height;
    layer->resource_bits = bits;
    layer->field_0c = (short)zero;
    layer->width = (short)width;
    layer->field_1c = (short)field_1c;
    layer->source_y = (short)source_y;
    layer->clip_x = (short)clip_x;
    layer->active_state = 1;
    layer->mode_or_frame = 0x17;
    layer->clip_y = (short)clip_y;
    layer->source_x = (short)zero;
    layer->OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
    return 1;
}

extern "C" int __stdcall OtInitRiverSpriteLayerFromResourceAlt6_00428d70_RealCpp(
    void* module,
    const void* resource_name,
    RiverSpriteLayer_00428d70* sprite,
    void** resource_handle,
    void*,
    volatile int width,
    volatile int height,
    int clip_x,
    volatile int clip_y,
    volatile int source_y,
    volatile int field_1c)
{
    register void* module_handle = module;
    void* resource_info =
        PTR_FindResourceA_00428d70(module_handle, resource_name, (const void*)10);
    register void* resource_data =
        PTR_LoadResource_00428d70(module_handle, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    register void* bits = PTR_LockResource_00428d70(resource_data);
    register RiverSpriteLayer_00428d70* layer = sprite;
    register int zero = 0;

    layer->field_36 = (short)zero;
    layer->height = (short)height;
    layer->resource_bits = bits;
    layer->field_0c = (short)zero;
    layer->width = (short)width;
    layer->field_1c = (short)field_1c;
    layer->source_y = (short)source_y;
    layer->clip_x = (short)clip_x;
    layer->active_state = 1;
    layer->mode_or_frame = 0x17;
    layer->clip_y = (short)clip_y;
    layer->source_x = (short)zero;
    layer->OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
    return 1;
}

extern "C" int __stdcall OtInitRiverSpriteLayerFromResourceAlt7_00428d70_RealCpp(
    void* module,
    const void* resource_name,
    RiverSpriteLayer_00428d70* sprite,
    void** resource_handle,
    void*,
    volatile int width,
    volatile int height,
    volatile int clip_x,
    int clip_y,
    volatile int source_y,
    volatile int field_1c)
{
    register void* module_handle = module;
    void* resource_info =
        PTR_FindResourceA_00428d70(module_handle, resource_name, (const void*)10);
    register void* resource_data =
        PTR_LoadResource_00428d70(module_handle, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    register void* bits = PTR_LockResource_00428d70(resource_data);
    register RiverSpriteLayer_00428d70* layer = sprite;
    register int zero = 0;

    layer->field_36 = (short)zero;
    layer->height = (short)height;
    layer->resource_bits = bits;
    layer->field_0c = (short)zero;
    layer->width = (short)width;
    layer->field_1c = (short)field_1c;
    layer->source_y = (short)source_y;
    {
        volatile short* clip_x_slot = &layer->clip_x;
        *clip_x_slot = (short)clip_x;
    }
    layer->active_state = 1;
    layer->mode_or_frame = 0x17;
    layer->clip_y = (short)clip_y;
    layer->source_x = (short)zero;
    layer->OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
    return 1;
}

extern "C" int __stdcall OtInitRiverSpriteLayerFromResourceAlt8_00428d70_RealCpp(
    void* module,
    const void* resource_name,
    RiverSpriteLayer_00428d70* sprite,
    void** resource_handle,
    void*,
    volatile int width,
    volatile int height,
    volatile int clip_x,
    volatile int clip_y,
    volatile int source_y,
    volatile int field_1c)
{
    register void* module_handle = module;
    void* resource_info =
        PTR_FindResourceA_00428d70(module_handle, resource_name, (const void*)10);
    register void* resource_data =
        PTR_LoadResource_00428d70(module_handle, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    register void* bits = PTR_LockResource_00428d70(resource_data);
    register RiverSpriteLayer_00428d70* layer = sprite;
    register int zero = 0;

    layer->field_36 = (short)zero;
    layer->height = (short)height;
    layer->resource_bits = bits;
    layer->field_0c = (short)zero;
    layer->width = (short)width;
    layer->field_1c = (short)field_1c;
    layer->source_y = (short)source_y;
    layer->clip_x = (short)clip_x;
    register int clip_y_value = clip_y;
    layer->active_state = 1;
    layer->mode_or_frame = 0x17;
    layer->clip_y = (short)clip_y_value;
    layer->source_x = (short)zero;
    layer->OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
    return 1;
}

extern "C" int __stdcall OtInitRiverSpriteLayerFromResourceAlt9_00428d70_RealCpp(
    void* module,
    const void* resource_name,
    RiverSpriteLayer_00428d70* sprite,
    void** resource_handle,
    void*,
    volatile int width,
    volatile int height,
    volatile int clip_x,
    int clip_y,
    volatile int source_y,
    volatile int field_1c)
{
    register void* module_handle = module;
    void* resource_info =
        PTR_FindResourceA_00428d70(module_handle, resource_name, (const void*)10);
    register void* resource_data =
        PTR_LoadResource_00428d70(module_handle, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    register void* bits = PTR_LockResource_00428d70(resource_data);
    register RiverSpriteLayer_00428d70* layer = sprite;
    register int zero = 0;

    layer->field_36 = (short)zero;
    layer->height = (short)height;
    layer->resource_bits = bits;
    layer->field_0c = (short)zero;
    layer->width = (short)width;
    layer->field_1c = (short)field_1c;
    layer->source_y = (short)source_y;
    layer->clip_x = (short)clip_x;
    register int clip_y_value = *(volatile int*)&clip_y;
    layer->active_state = 1;
    layer->mode_or_frame = 0x17;
    layer->clip_y = (short)clip_y_value;
    layer->source_x = (short)zero;
    layer->OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
    return 1;
}

extern "C" int __stdcall OtInitRiverSpriteLayerFromResourceAlt10_00428d70_RealCpp(
    void* module,
    const void* resource_name,
    RiverSpriteLayer_00428d70* sprite,
    void** resource_handle,
    void*,
    volatile int width,
    volatile int height,
    volatile int clip_x,
    int clip_y,
    volatile int source_y,
    volatile int field_1c)
{
    register void* module_handle = module;
    void* resource_info =
        PTR_FindResourceA_00428d70(module_handle, resource_name, (const void*)10);
    register void* resource_data =
        PTR_LoadResource_00428d70(module_handle, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    register void* bits = PTR_LockResource_00428d70(resource_data);
    register RiverSpriteLayer_00428d70* layer = sprite;
    register int zero = 0;

    layer->field_36 = (short)zero;
    layer->height = (short)height;
    layer->resource_bits = bits;
    layer->field_0c = (short)zero;
    layer->width = (short)width;
    layer->field_1c = (short)field_1c;
    layer->source_y = (short)source_y;
    layer->clip_x = (short)clip_x;
    register int clip_y_value;
    layer->active_state = (clip_y_value = *(volatile int*)&clip_y, 1);
    layer->mode_or_frame = 0x17;
    layer->clip_y = (short)clip_y_value;
    layer->source_x = (short)zero;
    layer->OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
    return 1;
}

extern "C" int __stdcall OtInitRiverSpriteLayerFromResourceAlt11_00428d70_RealCpp(
    void* module,
    const void* resource_name,
    RiverSpriteLayer_00428d70* sprite,
    void** resource_handle,
    void*,
    volatile int width,
    volatile int height,
    volatile int clip_x,
    int clip_y,
    volatile int source_y,
    volatile int field_1c)
{
    register void* module_handle = module;
    void* resource_info =
        PTR_FindResourceA_00428d70(module_handle, resource_name, (const void*)10);
    register void* resource_data =
        PTR_LoadResource_00428d70(module_handle, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    register void* bits = PTR_LockResource_00428d70(resource_data);
    register RiverSpriteLayer_00428d70* layer = sprite;
    register int zero = 0;

    layer->field_36 = (short)zero;
    layer->height = (short)height;
    layer->resource_bits = bits;
    layer->field_0c = (short)zero;
    layer->width = (short)width;
    layer->field_1c = (short)field_1c;
    layer->source_y = (short)source_y;
    layer->clip_x = (short)clip_x;
    register int clip_y_value = clip_y;
    *(int*)((char*)layer + 4) = 1;
    *(short*)((char*)layer + 0x10) = 0x17;
    layer->clip_y = (short)clip_y_value;
    *(short*)((char*)layer + 0x1a) = (short)zero;
    layer->OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
    return 1;
}

extern "C" int __stdcall OtInitRiverSpriteLayerFromResourceAlt12_00428d70_RealCpp(
    void* module,
    const void* resource_name,
    RiverSpriteLayer_00428d70* sprite,
    void** resource_handle,
    void*,
    volatile int width,
    volatile int height,
    int clip_x,
    int clip_y,
    volatile int source_y,
    volatile int field_1c)
{
    register void* module_handle = module;
    void* resource_info =
        PTR_FindResourceA_00428d70(module_handle, resource_name, (const void*)10);
    register void* resource_data =
        PTR_LoadResource_00428d70(module_handle, resource_info);
    *resource_handle = resource_data;
    if (resource_data == 0) {
        return 0;
    }

    register void* bits = PTR_LockResource_00428d70(resource_data);
    register RiverSpriteLayer_00428d70* layer = sprite;
    register int zero = 0;

    layer->field_36 = (short)zero;
    layer->height = (short)height;
    layer->resource_bits = bits;
    layer->field_0c = (short)zero;
    layer->width = (short)width;
    layer->field_1c = (short)field_1c;
    layer->source_y = (short)source_y;
    layer->clip_x = (short)clip_x;
    layer->active_state = 1;
    layer->mode_or_frame = 0x17;
    layer->clip_y = (short)clip_y;
    layer->source_x = (short)zero;
    layer->OtResetSpriteBlitterBitmapInfo_00428d70_RealCpp();
    return 1;
}

#pragma optimize("", on)
