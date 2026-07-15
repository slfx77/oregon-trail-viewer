#ifndef OTWIN_TRAIL_ACCEPTED_SEMANTIC_DEPENDENCIES_H
#define OTWIN_TRAIL_ACCEPTED_SEMANTIC_DEPENDENCIES_H

// Product-facing declarations for byte-verified semantic implementations.
// Keep callers on the accepted bodies instead of the matcher-only dependency
// aliases that live in excluded staging translation units.

#pragma pack(push, 1)
struct PartyHealthScoreState_00419560_80pct {
    char reserved_000[0x9a];
    short health_penalty_a;
    short health_penalty_b;
    short wagon_wheels;
    short wagon_axles;
    short wagon_tongues;
    short food_from_plants;
    short food_from_hunting;

    short OtComputePartyHealthScoreAlt1_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt2_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt3_00419560_80pct() const;
    int OtComputePartyHealthScoreAlt4_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt5_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt6_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt7_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt8_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt9_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt10_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt11_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt12_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt13_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt14_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt15_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt16_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt17_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt18_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt19_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt20_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt21_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt22_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt23_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt24_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt25_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt26_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt27_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt28_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt29_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt30_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt31_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt32_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt33_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt34_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt35_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt36_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt37_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt38_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt39_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt40_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt41_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt42_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt43_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt44_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt45_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt46_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt47_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt48_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt49_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt50_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt51_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt52_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt53_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt54_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt55_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt56_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt57_00419560_80pct() const;
    short OtComputePartyHealthScoreAlt58_00419560_80pct() const;
};
#pragma pack(pop)

extern "C" short __fastcall
OtChooseRandomLivingPartyMemberSlotAlt27NoAsm_004195f0_40pct(
    const void* journey);

extern "C" int __cdecl
OtRunModalDialogAndRefreshParentAlt1_00401530_38pct(
    void* instance,
    void* parent_window,
    void* dialog_proc,
    const char* template_name,
    long init_param);

extern "C" void __cdecl OtStopMidiAudioDirectImport_0040d010_RealCpp();
extern "C" void __cdecl OtCloseWaveAudioDevice_0040d0a0_RealCpp();
extern "C" void __cdecl OtCloseMidiAudioDeviceNoAsm_0040ccf0_RealCpp();

#endif
