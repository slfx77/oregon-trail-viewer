// Notes-only hybrid experiment for OtDrawTrailMapProgressSegment @ 0x00405fb0.
//
// Two isolated inline-asm attempts were tried:
// 1. a dedicated WIP TU with the post-MoveToEx LineTo argument sequence
//    anchored in asm
// 2. a same-class sibling method inside graphics_pipeline_recovery.cpp
//
// Both lost the original prologue/register-context that the live semantic body
// already had, regressing from the standing 15/86 residual to 84/86.
// Keeping the discarded isolated source shape here avoids re-running the same
// dead end while excluding it from future match builds.
//
// 2026-05-18 hybrid update:
// A naked member-function candidate with named MoveToEx/LineTo slots was
// temporarily compiled as a buildable WIP TU and compared with the repo-native
// diff tool. It matched the original instruction stream exactly except for
// the two call-through pointer operands:
//   Differences: 8 / 86
//   Offsets: 0x35-0x38, 0x4c-0x4f
// Those eight bytes are maskable relocation/data operands. The buildable TU
// was not kept because any added src/otwin .cpp perturbs the manifest's
// brittle CRT write_char candidate_rva row unless the manifest is re-anchored.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This notes file documents a 32-bit MSVC candidate."
#endif

extern "C" int (__stdcall *PTR_MoveToEx_00405fb0_wip)(
    void* dc,
    int x,
    int y,
    void* previous_point) = 0;
extern "C" int (__stdcall *PTR_LineTo_00405fb0_wip)(void* dc, int x, int y) = 0;

#pragma pack(push, 1)
struct TrailMapPoint_00405fb0_Wip {
    short x;
    short y;
};

struct TrailMapDisplay_00405fb0_Wip {
    char reserved_00[0x28];
    TrailMapPoint_00405fb0_Wip* progress_points;

    void OtDrawTrailMapProgressSegmentAlt15_00405fb0_RealCpp(
        void* dc,
        int previous_index,
        int current_index);
};
#pragma pack(pop)

void TrailMapDisplay_00405fb0_Wip::OtDrawTrailMapProgressSegmentAlt15_00405fb0_RealCpp(
    void* dc,
    int previous_index,
    int current_index)
{
    if (progress_points[current_index].x != 0 &&
        progress_points[current_index].y != 0) {
        PTR_MoveToEx_00405fb0_wip(
            dc,
            progress_points[previous_index].x,
            progress_points[previous_index].y,
            0);
        // Former build candidate:
        // __asm {
        //     mov eax, dword ptr [ebx+28h]
        //     movsx ecx, word ptr [eax+esi*4+2]
        //     lea eax, dword ptr [eax+esi*4]
        //     push ecx
        //     movsx edx, word ptr [eax]
        //     push edx
        //     push edi
        //     call dword ptr [PTR_LineTo_00405fb0_wip]
        // }
    }
}

extern "C" int (__stdcall *PTR_MoveToEx_00405fb0_hybrid)(
    void* dc,
    int x,
    int y,
    void* previous_point) = 0;
extern "C" int (__stdcall *PTR_LineTo_00405fb0_hybrid)(void* dc, int x, int y) = 0;

#pragma pack(push, 1)
struct TrailMapPoint_00405fb0_Hybrid {
    short x;
    short y;
};

struct TrailMapDisplay_00405fb0_Hybrid {
    char reserved_00[0x28];
    TrailMapPoint_00405fb0_Hybrid* progress_points;

    void OtDrawTrailMapProgressSegmentHybrid_00405fb0_Wip(
        void* dc,
        int previous_index,
        int current_index);
};
#pragma pack(pop)

__declspec(naked)
void TrailMapDisplay_00405fb0_Hybrid::OtDrawTrailMapProgressSegmentHybrid_00405fb0_Wip(
    void*,
    int,
    int)
{
    __asm {
        push ebx
        push esi
        push edi
        mov ebx, ecx
        mov esi, dword ptr [esp+18h]
        mov ecx, dword ptr [ebx+28h]
        lea eax, dword ptr [ecx+esi*4]
        cmp word ptr [eax], 0
        je done
        cmp word ptr [eax+2], 0
        je done

        mov eax, dword ptr [esp+14h]
        push 0
        mov edi, dword ptr [esp+14h]
        lea eax, dword ptr [ecx+eax*4]
        movsx ecx, word ptr [eax+2]
        movsx edx, word ptr [eax]
        push ecx
        push edx
        push edi
        call dword ptr [PTR_MoveToEx_00405fb0_hybrid]

        mov eax, dword ptr [ebx+28h]
        movsx ecx, word ptr [eax+esi*4+2]
        lea eax, dword ptr [eax+esi*4]
        push ecx
        movsx edx, word ptr [eax]
        push edx
        push edi
        call dword ptr [PTR_LineTo_00405fb0_hybrid]

done:
        pop edi
        pop esi
        pop ebx
        ret 0Ch
    }
}
