// Isolated source-shaping candidates for FUN_0042fc30 / 0x0002fc30.
//
// Define OTWIN_ENABLE_TRAIL_GAME_COMMAND_POSTLUDE_20260603_WIP for local
// measurements. The manifest symbol is currently owned by the drain-to-0
// scaffold, so this file stays default-disabled in ordinary candidate builds.

#if defined(OTWIN_ENABLE_TRAIL_GAME_COMMAND_POSTLUDE_20260603_WIP)

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void* __cdecl memset(void* destination, int value, unsigned int size);
#pragma intrinsic(memset)

struct TrailGameListEntryPostlude_0042fc30 {
    char primary[20];
    char secondary[11];
};

struct TrailGameScoreListPostlude_0042fc30 {
    int count;
    TrailGameListEntryPostlude_0042fc30 entries[10];

    int InsertRankedScoreBaseline(int primary_value, int secondary_value);
    int InsertRankedScoreCommaPointer(int primary_value, int secondary_value);
    int InsertRankedScoreCommaPointerSecondRegister(
        int primary_value,
        int secondary_value);
    int InsertRankedScoreValueLocalsFirst(
        int primary_value,
        int secondary_value);
    int InsertRankedScoreRegisterValuesFirst(
        int primary_value,
        int secondary_value);
    int InsertRankedScorePreClearValueLocals(
        int primary_value,
        int secondary_value);
    int InsertRankedScorePointerAlias(
        int primary_value,
        int secondary_value);
    int InsertRankedScorePreClearLateSecond(
        int primary_value,
        int secondary_value);
    int InsertRankedScorePreClearRegisterLateSecond(
        int primary_value,
        int secondary_value);
    int InsertRankedScorePreClearLatePrimaryProbe(
        int primary_value,
        int secondary_value);
    int InsertRankedScoreVolatileParamReloadProbe(
        int primary_value,
        int secondary_value);
    int InsertRankedScoreDirectCallControl(
        int primary_value,
        int secondary_value);
    void RemoveScoreAt(int index);
    void RepaintScoreList();
};

extern "C" int __cdecl wsprintfA(char* buffer, const char* format, ...);
extern "C" int (__cdecl *PTR_wsprintfA_postlude_0042fc30)(
    char* buffer,
    const char* format,
    ...) = 0;

extern "C" const char g_trailScorePrimaryFormat_postlude_0042fc30[] = "%d";
extern "C" const char g_trailScoreSecondaryFormat_postlude_0042fc30[] = "%d";

extern "C" int __cdecl ParseTrailScoreText_postlude_0042fc30(const char* text)
{
    int value = 0;
    while (*text >= '0' && *text <= '9') {
        value = value * 10 + (*text - '0');
        ++text;
    }
    return value;
}

int TrailGameScoreListPostlude_0042fc30::InsertRankedScoreBaseline(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreListPostlude_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = ParseTrailScoreText_postlude_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntryPostlude_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->RemoveScoreAt(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntryPostlude_0042fc30));
        register int first_value = primary_value;
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score = PTR_wsprintfA_postlude_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScorePrimaryFormat_postlude_0042fc30,
            first_value);
        int second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreSecondaryFormat_postlude_0042fc30,
            second_value);
        list->RepaintScoreList();
    }

    return inserted;
}

int TrailGameScoreListPostlude_0042fc30::InsertRankedScoreCommaPointer(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreListPostlude_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = ParseTrailScoreText_postlude_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntryPostlude_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->RemoveScoreAt(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntryPostlude_0042fc30));
        register int first_value;
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score = (first_value = primary_value, PTR_wsprintfA_postlude_0042fc30);
        format_score(
            list->entries[index].primary,
            g_trailScorePrimaryFormat_postlude_0042fc30,
            first_value);
        int second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreSecondaryFormat_postlude_0042fc30,
            second_value);
        list->RepaintScoreList();
    }

    return inserted;
}

int TrailGameScoreListPostlude_0042fc30::InsertRankedScoreCommaPointerSecondRegister(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreListPostlude_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = ParseTrailScoreText_postlude_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntryPostlude_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->RemoveScoreAt(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntryPostlude_0042fc30));
        register int first_value;
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score = (first_value = primary_value, PTR_wsprintfA_postlude_0042fc30);
        format_score(
            list->entries[index].primary,
            g_trailScorePrimaryFormat_postlude_0042fc30,
            first_value);
        register int second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreSecondaryFormat_postlude_0042fc30,
            second_value);
        list->RepaintScoreList();
    }

    return inserted;
}

int TrailGameScoreListPostlude_0042fc30::InsertRankedScoreValueLocalsFirst(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreListPostlude_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = ParseTrailScoreText_postlude_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntryPostlude_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->RemoveScoreAt(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntryPostlude_0042fc30));
        int first_value = primary_value;
        int second_value = secondary_value;
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score = PTR_wsprintfA_postlude_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScorePrimaryFormat_postlude_0042fc30,
            first_value);
        format_score(
            list->entries[index].secondary,
            g_trailScoreSecondaryFormat_postlude_0042fc30,
            second_value);
        list->RepaintScoreList();
    }

    return inserted;
}

int TrailGameScoreListPostlude_0042fc30::InsertRankedScoreRegisterValuesFirst(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreListPostlude_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = ParseTrailScoreText_postlude_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntryPostlude_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->RemoveScoreAt(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntryPostlude_0042fc30));
        register int first_value = primary_value;
        register int second_value = secondary_value;
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score = PTR_wsprintfA_postlude_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScorePrimaryFormat_postlude_0042fc30,
            first_value);
        format_score(
            list->entries[index].secondary,
            g_trailScoreSecondaryFormat_postlude_0042fc30,
            second_value);
        list->RepaintScoreList();
    }

    return inserted;
}

int TrailGameScoreListPostlude_0042fc30::InsertRankedScorePreClearValueLocals(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreListPostlude_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = ParseTrailScoreText_postlude_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntryPostlude_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->RemoveScoreAt(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        int first_value = primary_value;
        int second_value = secondary_value;
        memset(&list->entries[index], 0, sizeof(TrailGameListEntryPostlude_0042fc30));
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score = PTR_wsprintfA_postlude_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScorePrimaryFormat_postlude_0042fc30,
            first_value);
        format_score(
            list->entries[index].secondary,
            g_trailScoreSecondaryFormat_postlude_0042fc30,
            second_value);
        list->RepaintScoreList();
    }

    return inserted;
}

int TrailGameScoreListPostlude_0042fc30::InsertRankedScorePointerAlias(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreListPostlude_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = ParseTrailScoreText_postlude_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntryPostlude_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->RemoveScoreAt(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntryPostlude_0042fc30));
        int first_value = primary_value;
        int (__cdecl **format_score_slot)(char*, const char*, ...);
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score_slot = &PTR_wsprintfA_postlude_0042fc30;
        format_score = *format_score_slot;
        format_score(
            list->entries[index].primary,
            g_trailScorePrimaryFormat_postlude_0042fc30,
            first_value);
        int second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreSecondaryFormat_postlude_0042fc30,
            second_value);
        list->RepaintScoreList();
    }

    return inserted;
}

int TrailGameScoreListPostlude_0042fc30::InsertRankedScorePreClearLateSecond(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreListPostlude_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = ParseTrailScoreText_postlude_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntryPostlude_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->RemoveScoreAt(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        int first_value = primary_value;
        memset(&list->entries[index], 0, sizeof(TrailGameListEntryPostlude_0042fc30));
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score = PTR_wsprintfA_postlude_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScorePrimaryFormat_postlude_0042fc30,
            first_value);
        int second_value;
        second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreSecondaryFormat_postlude_0042fc30,
            second_value);
        list->RepaintScoreList();
    }

    return inserted;
}

int TrailGameScoreListPostlude_0042fc30::
    InsertRankedScorePreClearRegisterLateSecond(
        int primary_value,
        int secondary_value)
{
    register TrailGameScoreListPostlude_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = ParseTrailScoreText_postlude_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntryPostlude_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->RemoveScoreAt(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        int first_value = primary_value;
        memset(&list->entries[index], 0, sizeof(TrailGameListEntryPostlude_0042fc30));
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score = PTR_wsprintfA_postlude_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScorePrimaryFormat_postlude_0042fc30,
            first_value);
        register int second_value;
        second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreSecondaryFormat_postlude_0042fc30,
            second_value);
        list->RepaintScoreList();
    }

    return inserted;
}

int TrailGameScoreListPostlude_0042fc30::
    InsertRankedScorePreClearLatePrimaryProbe(
        int primary_value,
        int secondary_value)
{
    register TrailGameScoreListPostlude_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = ParseTrailScoreText_postlude_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntryPostlude_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->RemoveScoreAt(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntryPostlude_0042fc30));
        register int first_value = primary_value;
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score = PTR_wsprintfA_postlude_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScorePrimaryFormat_postlude_0042fc30,
            first_value);
        int second_value;
        second_value = secondary_value;
        format_score(
            list->entries[index].secondary,
            g_trailScoreSecondaryFormat_postlude_0042fc30,
            second_value);
        list->RepaintScoreList();
    }

    return inserted;
}

int TrailGameScoreListPostlude_0042fc30::
    InsertRankedScoreVolatileParamReloadProbe(
        int primary_value,
        int secondary_value)
{
    register TrailGameScoreListPostlude_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = ParseTrailScoreText_postlude_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntryPostlude_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->RemoveScoreAt(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        memset(&list->entries[index], 0, sizeof(TrailGameListEntryPostlude_0042fc30));
        register int first_value =
            *reinterpret_cast<volatile int*>(&primary_value);
        int (__cdecl *format_score)(char*, const char*, ...);
        format_score = PTR_wsprintfA_postlude_0042fc30;
        format_score(
            list->entries[index].primary,
            g_trailScorePrimaryFormat_postlude_0042fc30,
            first_value);
        register int second_value =
            *reinterpret_cast<volatile int*>(&secondary_value);
        format_score(
            list->entries[index].secondary,
            g_trailScoreSecondaryFormat_postlude_0042fc30,
            second_value);
        list->RepaintScoreList();
    }

    return inserted;
}

void TrailGameScoreListPostlude_0042fc30::RemoveScoreAt(int index)
{
    register TrailGameScoreListPostlude_0042fc30* list = this;

    if (index < list->count) {
        while (index + 1 < list->count) {
            list->entries[index] = list->entries[index + 1];
            ++index;
        }
        --list->count;
        memset(
            &list->entries[list->count],
            0,
            sizeof(TrailGameListEntryPostlude_0042fc30));
    }
}

int TrailGameScoreListPostlude_0042fc30::InsertRankedScoreDirectCallControl(
    int primary_value,
    int secondary_value)
{
    register TrailGameScoreListPostlude_0042fc30* list = this;
    register char* cursor = list->entries[0].secondary;
    int inserted = 0;
    int index = 0;

    do {
        int parsed_score = ParseTrailScoreText_postlude_0042fc30(cursor);
        if (secondary_value > parsed_score) {
            inserted = 1;
        } else {
            cursor += sizeof(TrailGameListEntryPostlude_0042fc30);
            ++index;
        }
    } while (index < list->count && inserted == 0);

    if (list->count < 9) {
        inserted = 1;
    }

    if (inserted != 0) {
        if (list->count == 10) {
            list->RemoveScoreAt(list->count - 1);
        }

        int old_count = ++list->count;
        --old_count;
        while (old_count > index) {
            list->entries[old_count] = list->entries[old_count - 1];
            --old_count;
        }

        int first_value = primary_value;
        int second_value = secondary_value;
        memset(&list->entries[index], 0, sizeof(TrailGameListEntryPostlude_0042fc30));
        wsprintfA(
            list->entries[index].primary,
            g_trailScorePrimaryFormat_postlude_0042fc30,
            first_value);
        wsprintfA(
            list->entries[index].secondary,
            g_trailScoreSecondaryFormat_postlude_0042fc30,
            second_value);
        list->RepaintScoreList();
    }

    return inserted;
}

void TrailGameScoreListPostlude_0042fc30::RepaintScoreList()
{
}

#pragma optimize("", on)

#endif
