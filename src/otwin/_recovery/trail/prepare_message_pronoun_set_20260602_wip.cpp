// Isolated readable WIP for OtPrepareMessagePronounSet @ 0x0041aac0.
//
// Default-disabled so ordinary match-candidate builds keep using the manifest's
// current shared-WIP symbol. Enable only for focused byte-shaping experiments:
// /DOTWIN_ENABLE_PREPARE_MESSAGE_PRONOUN_SET_20260602_WIP

#if defined(OTWIN_ENABLE_PREPARE_MESSAGE_PRONOUN_SET_20260602_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

typedef int (__stdcall *LoadStringAFn_0041aac0)(
    void* instance,
    unsigned int string_id,
    char* buffer,
    int buffer_max);
typedef unsigned long (__stdcall *CharUpperBuffAFn_0041aac0)(
    char* buffer,
    unsigned long length);

extern "C" void* g_resourceModule;
extern "C" void* g_journeyState;
extern "C" LoadStringAFn_0041aac0 PTR_LoadStringA_0041aac0 = 0;
extern "C" CharUpperBuffAFn_0041aac0 PTR_CharUpperBuffA_0041aac0 = 0;
extern "C" short __fastcall OtCountLivingPartyMembers_RealCpp(const void* party);

#pragma pack(push, 1)
struct TrailEventTextRuntime_0041aac0_20260602 {
    char* name_pointer;                 // +0x00
    char* active_name_pointer;          // +0x04
    char reserved_08[0x08];
    short cached_pronoun_mode;          // +0x10
    char reserved_12[0x0a];
    char subject_text[0x0a];            // +0x1c
    char capitalized_subject_text[0x0a];// +0x26
    char object_text[0x0a];             // +0x30
    char possessive_text[0x0a];         // +0x3a
    char verb_text[0x0a];               // +0x44
    char capitalized_verb_text[0x0a];   // +0x4e
    char possessive_noun_text[0x0a];    // +0x58
    char reflexive_text[0x0a];          // +0x62

    void OtPrepareMessagePronounSet_0001aac0_Wip(short requested_mode);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

void TrailEventTextRuntime_0041aac0_20260602::
    OtPrepareMessagePronounSet_0001aac0_Wip(short requested_mode)
{
    short mode;

    if (requested_mode < 0 || requested_mode >= 3) {
        return;
    }

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) > 1 &&
        requested_mode == 1) {
        mode = 2;
    } else {
        mode = requested_mode;
    }

    if (cached_pronoun_mode == mode) {
        return;
    }

    {
        register int string_base = static_cast<int>(mode);
        register LoadStringAFn_0041aac0 load_string =
            PTR_LoadStringA_0041aac0;

        load_string(
            g_resourceModule,
            static_cast<unsigned int>(string_base + 0x226),
            subject_text,
            10);
        load_string(
            g_resourceModule,
            static_cast<unsigned int>(string_base + 0x226),
            capitalized_subject_text,
            10);
        PTR_CharUpperBuffA_0041aac0(capitalized_subject_text, 1);
        load_string(
            g_resourceModule,
            static_cast<unsigned int>(string_base + 0x229),
            object_text,
            10);
        load_string(
            g_resourceModule,
            static_cast<unsigned int>(string_base + 0x22c),
            possessive_text,
            10);
        load_string(
            g_resourceModule,
            static_cast<unsigned int>(string_base + 0x231),
            verb_text,
            10);
        load_string(
            g_resourceModule,
            static_cast<unsigned int>(string_base + 0x231),
            capitalized_verb_text,
            10);
        load_string(
            g_resourceModule,
            static_cast<unsigned int>(string_base + 0x237),
            reflexive_text,
            10);
        load_string(
            g_resourceModule,
            static_cast<unsigned int>(string_base + 0x234),
            possessive_noun_text,
            10);
        PTR_CharUpperBuffA_0041aac0(capitalized_verb_text, 1);
    }

    cached_pronoun_mode = mode;

    if (OtCountLivingPartyMembers_RealCpp(g_journeyState) == 1 &&
        requested_mode == 1) {
        active_name_pointer = subject_text;
        return;
    }

    active_name_pointer = name_pointer;
}

#pragma optimize("", on)

#endif
