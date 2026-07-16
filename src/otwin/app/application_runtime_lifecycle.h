#ifndef OTWIN_APPLICATION_RUNTIME_LIFECYCLE_H
#define OTWIN_APPLICATION_RUNTIME_LIFECYCLE_H

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This product header requires the 32-bit Microsoft compiler."
#endif

#pragma pack(push, 1)

struct ApplicationPositionedBitmap_004044f0 {
    unsigned long bitmap_info_handle;
    unsigned long indexed_pixels_handle;
    unsigned long bitmap_info;
    unsigned long indexed_pixels;
    short left;
    short top;
    short width;
    short height;
    int left_int;
    int top_int;
    int right;
    int bottom;

    ApplicationPositionedBitmap_004044f0();
    ~ApplicationPositionedBitmap_004044f0();
};

class MainWindowRuntimeObject_00405a40 {
public:
    virtual long OtDispatchWindowMessage_004039d0_ProductWip(
        unsigned int message,
        unsigned int wparam,
        long lparam);

    void* main_window;
    int runtime_active;
    int reserved_0c;
    int interaction_state;
    ApplicationPositionedBitmap_004044f0 backdrop;
    ApplicationPositionedBitmap_004044f0 title;
    ApplicationPositionedBitmap_004044f0 guide;
    ApplicationPositionedBitmap_004044f0 wagon;
    ApplicationPositionedBitmap_004044f0* active_overlay;
    unsigned int overlay_timer;
    int should_start_overlay_timer;

    void OtInitPaletteBrushes_Product_00403530();
    MainWindowRuntimeObject_00405a40();
    ~MainWindowRuntimeObject_00405a40();
};

#pragma pack(pop)

#endif
