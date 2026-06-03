// Isolated semantic WIP for OtAnimateTrailViewportFillPalette @ 0x004070a0.
//
// Keep this file out of the accepted manifest until byte-closed. The current
// manifest row still targets _OtAnimateTrailViewportFillPalette_000070a0_Wip
// from the shared drain scaffold, so this TU uses a unique symbol name.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct PaletteEntry_004070a0_20260603 {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char flags;
};

struct JourneyState_004070a0_20260603 {
    char reserved_000[0x50];
    short trail_condition;
    char reserved_052[0x02];
    short light_level;
    short winter_overlay_days;
    char reserved_058[0x02];
    short route_stop_flags;
};
#pragma pack(pop)

typedef int (__stdcall *AnimatePaletteProc_004070a0_20260603)(
    void* palette,
    unsigned int start_index,
    unsigned int entry_count,
    PaletteEntry_004070a0_20260603* entries);

typedef unsigned int (__stdcall *GetPaletteEntriesProc_004070a0_20260603)(
    void* palette,
    unsigned int start_index,
    unsigned int entry_count,
    PaletteEntry_004070a0_20260603* entries);

extern "C" int g_trailViewportPaletteAnimationEnabled_004070a0_20260603 = 0;
extern "C" int g_trailViewportPaletteStepDivisor_004070a0_20260603 = 1;
extern "C" void* g_trailViewportPalette_004070a0_20260603 = 0;
extern "C" JourneyState_004070a0_20260603*
    g_trailJourneyState_004070a0_20260603 = 0;
extern "C" AnimatePaletteProc_004070a0_20260603
    PTR_AnimatePalette_004070a0_20260603 = 0;
extern "C" GetPaletteEntriesProc_004070a0_20260603
    PTR_GetPaletteEntries_004070a0_20260603 = 0;

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __stdcall
OtAnimateTrailViewportFillPalette_20260603_Wip(int frame)
{
    register int step;
    register int limit;
    register AnimatePaletteProc_004070a0_20260603 animate_palette;
    register PaletteEntry_004070a0_20260603* entry_pointer;
    PaletteEntry_004070a0_20260603 entry;

    if (g_trailViewportPaletteAnimationEnabled_004070a0_20260603 == 0) {
        return;
    }

    step = 0x40 / g_trailViewportPaletteStepDivisor_004070a0_20260603;

    if (g_trailJourneyState_004070a0_20260603->winter_overlay_days > 0) {
        *(unsigned long*)&entry = 0x00fffcfcul;
    } else {
        *(unsigned long*)&entry = 0x0000fa3aul;
        if (g_trailJourneyState_004070a0_20260603->light_level <= 20) {
            *(unsigned long*)&entry = 0x0000aadcul;
        }
    }

    entry.flags = 1;
    animate_palette = PTR_AnimatePalette_004070a0_20260603;
    animate_palette(
        g_trailViewportPalette_004070a0_20260603,
        0xe3,
        1,
        &entry);
    entry_pointer = &entry;

    if (frame == 2 &&
        g_trailJourneyState_004070a0_20260603->route_stop_flags == 0) {
        PTR_GetPaletteEntries_004070a0_20260603(
            g_trailViewportPalette_004070a0_20260603,
            0xe2,
            1,
            &entry);

        if (g_trailJourneyState_004070a0_20260603->trail_condition <= 1) {
            if ((int)entry.red > step) {
                entry.red = (unsigned char)(entry.red - (unsigned char)step);
            } else {
                entry.red = 0;
            }

            if ((int)entry.green > step) {
                entry.green =
                    (unsigned char)(entry.green - (unsigned char)step);
            } else {
                entry.green = 0;
            }

            if ((int)entry.red < step && (int)entry.green < step) {
                if ((int)entry.blue > step) {
                    entry.blue =
                        (unsigned char)(entry.blue - (unsigned char)step);
                } else {
                    entry.blue = 0;
                }
            }
        } else {
            step = step / 2;

            if ((int)entry.red > step) {
                entry.red = (unsigned char)(entry.red - (unsigned char)step);
            } else {
                entry.red = 0;
            }

            if ((int)entry.green > step) {
                entry.green =
                    (unsigned char)(entry.green - (unsigned char)step);
            } else {
                entry.green = 0;
            }

            if ((int)entry.blue > step) {
                entry.blue = (unsigned char)(entry.blue - (unsigned char)step);
            } else {
                entry.blue = 0;
            }
        }
    } else if (frame == 3 &&
               g_trailJourneyState_004070a0_20260603->route_stop_flags == 0) {
        PTR_GetPaletteEntries_004070a0_20260603(
            g_trailViewportPalette_004070a0_20260603,
            0xe2,
            1,
            &entry);

        if (g_trailJourneyState_004070a0_20260603->trail_condition <= 1) {
            if (entry_pointer->blue != 0xfa) {
                limit = (0x7d - step) * 2;
                if ((int)entry_pointer->blue < limit) {
                    entry_pointer->blue =
                        (unsigned char)(entry_pointer->blue +
                                        (unsigned char)(step * 2));
                } else {
                    entry_pointer->blue = 0xfa;
                }
            } else {
                limit = step * 2;

                if ((int)entry_pointer->red < 0x63 - limit) {
                    entry_pointer->red =
                        (unsigned char)(entry_pointer->red +
                                        (unsigned char)limit);
                } else {
                    entry_pointer->red = 0x63;
                }

                if ((int)entry_pointer->green < 0xd7 - limit) {
                    entry_pointer->green =
                        (unsigned char)(entry_pointer->green +
                                        (unsigned char)limit);
                } else {
                    entry_pointer->green = 0xd7;
                }
            }
        } else {
            if (entry.red < 200) {
                entry.red = (unsigned char)(entry.red + (unsigned char)step);
            } else {
                entry.red = 200;
            }

            if (entry.green < 200) {
                entry.green =
                    (unsigned char)(entry.green + (unsigned char)step);
            } else {
                entry.green = 200;
            }

            if (entry.blue < 200) {
                entry.blue = (unsigned char)(entry.blue + (unsigned char)step);
            } else {
                entry.blue = 200;
            }
        }
    } else {
        *(unsigned long*)&entry = 0x00fad763ul;
        if (g_trailJourneyState_004070a0_20260603->trail_condition > 1) {
            *(unsigned long*)&entry = 0x00c8c8c8ul;
        }
    }

    entry_pointer->flags = 1;
    animate_palette(
        g_trailViewportPalette_004070a0_20260603,
        0xe2,
        1,
        entry_pointer);
}

#pragma optimize("", on)
