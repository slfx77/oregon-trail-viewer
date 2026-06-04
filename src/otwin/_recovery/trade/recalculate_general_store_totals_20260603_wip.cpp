// Isolated recovery probes for OtRecalculateGeneralStoreTotals @ 0x00409560.
//
// Disabled by default. Enable locally with:
// /DOTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260603_PROBES=1

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260603_PROBES
#define OTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260603_PROBES 0
#endif

#if OTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260603_PROBES

extern "C" __declspec(dllimport) unsigned int __stdcall GetDlgItemInt(
    void* dialog,
    int item_id,
    int* translated,
    int is_signed);
extern "C" __declspec(dllimport) void* __stdcall GetDlgItem(
    void* dialog,
    int item_id);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(
    void* window,
    const char* text);
extern "C" __declspec(dllimport) int __stdcall wvsprintfA(
    char* buffer,
    const char* format,
    char* arglist);

extern "C" unsigned char* DAT_0043a094;
extern "C" int g_generalStorePriceTable_00409560_20260603[7] = {0};
extern "C" const char g_storeCurrencyFormat_00409560_20260603[] = "%4d.%02d";

struct StoreTotalFormatScratch_00409560_20260603 {
    int money[2];
    char text[9];
    char pad[3];
};

struct StoreTotalTextWords_00409560_20260603 {
    int first;
    int second;
    char ninth;
};

static __inline void OtClearStoreTotalText_00409560_20260603(
    char* text_buffer)
{
    *(int*)text_buffer = 0;
    *(int*)(text_buffer + 4) = 0;
    text_buffer[8] = 0;
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260603_RegisterDivisorWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    register char* text_buffer;
    register int divisor;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = scratch.text;
        divisor = 100;
        ++item_total;
        ++item_index;
        *(int*)text_buffer = 0;
        *(int*)(text_buffer + 4) = 0;
        text_buffer[8] = 0;

        scratch.money[0] = amount / divisor;
        scratch.money[1] = amount % divisor;
        wvsprintfA(
            text_buffer,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            text_buffer);

        total += amount;
    } while (item_total < item_totals + 7);

    divisor = 100;
    scratch.money[0] = total / divisor;
    scratch.money[1] = total % divisor;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260603_PlainDivisorWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    char* text_buffer;
    int divisor;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = scratch.text;
        divisor = 100;
        ++item_total;
        ++item_index;
        *(int*)text_buffer = 0;
        *(int*)(text_buffer + 4) = 0;
        text_buffer[8] = 0;

        scratch.money[0] = amount / divisor;
        scratch.money[1] = amount % divisor;
        wvsprintfA(
            text_buffer,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            text_buffer);

        total += amount;
    } while (item_total < item_totals + 7);

    divisor = 100;
    scratch.money[0] = total / divisor;
    scratch.money[1] = total % divisor;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260603_LateIndexWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    char* text_buffer;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = scratch.text;
        ++item_total;
        *(int*)text_buffer = 0;
        *(int*)(text_buffer + 4) = 0;
        text_buffer[8] = 0;

        scratch.money[0] = amount / 100;
        scratch.money[1] = amount % 100;
        wvsprintfA(
            text_buffer,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x622),
            text_buffer);

        total += amount;
        ++item_index;
    } while (item_total < item_totals + 7);

    scratch.money[0] = total / 100;
    scratch.money[1] = total % 100;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260603_CharClearWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        ++item_total;
        ++item_index;
        scratch.text[0] = 0;
        scratch.text[1] = 0;
        scratch.text[2] = 0;
        scratch.text[3] = 0;
        scratch.text[4] = 0;
        scratch.text[5] = 0;
        scratch.text[6] = 0;
        scratch.text[7] = 0;
        scratch.text[8] = 0;

        scratch.money[0] = amount / 100;
        scratch.money[1] = amount % 100;
        wvsprintfA(
            scratch.text,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            scratch.text);

        total += amount;
    } while (item_total < item_totals + 7);

    scratch.money[0] = total / 100;
    scratch.money[1] = total % 100;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260603_TextWordsWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    StoreTotalTextWords_00409560_20260603* text_words;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_words =
            (StoreTotalTextWords_00409560_20260603*)scratch.text;
        ++item_total;
        ++item_index;
        text_words->first = 0;
        text_words->second = 0;
        text_words->ninth = 0;

        scratch.money[0] = amount / 100;
        scratch.money[1] = amount % 100;
        wvsprintfA(
            scratch.text,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            scratch.text);

        total += amount;
    } while (item_total < item_totals + 7);

    scratch.money[0] = total / 100;
    scratch.money[1] = total % 100;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260603_InlineClearWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    char* text_buffer;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = scratch.text;
        ++item_total;
        ++item_index;
        OtClearStoreTotalText_00409560_20260603(text_buffer);

        scratch.money[0] = amount / 100;
        scratch.money[1] = amount % 100;
        wvsprintfA(
            text_buffer,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            text_buffer);

        total += amount;
    } while (item_total < item_totals + 7);

    scratch.money[0] = total / 100;
    scratch.money[1] = total % 100;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260603_InlineClearDivisorWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    register char* text_buffer;
    register int divisor;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = scratch.text;
        divisor = 100;
        ++item_total;
        ++item_index;
        OtClearStoreTotalText_00409560_20260603(text_buffer);

        scratch.money[0] = amount / divisor;
        scratch.money[1] = amount % divisor;
        wvsprintfA(
            text_buffer,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            text_buffer);

        total += amount;
    } while (item_total < item_totals + 7);

    divisor = 100;
    scratch.money[0] = total / divisor;
    scratch.money[1] = total % divisor;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260603_ScratchPointerWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    register StoreTotalFormatScratch_00409560_20260603* scratch_ptr;
    char* text_buffer;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;
    scratch_ptr = &scratch;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = scratch_ptr->text;
        ++item_total;
        ++item_index;
        *(int*)text_buffer = 0;
        *(int*)(text_buffer + 4) = 0;
        text_buffer[8] = 0;

        scratch_ptr->money[0] = amount / 100;
        scratch_ptr->money[1] = amount % 100;
        wvsprintfA(
            text_buffer,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch_ptr->money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            text_buffer);

        total += amount;
    } while (item_total < item_totals + 7);

    scratch_ptr->money[0] = total / 100;
    scratch_ptr->money[1] = total % 100;
    wvsprintfA(
        scratch_ptr->text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch_ptr->money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch_ptr->text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260603_ClearBeforeIncrementWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    register char* text_buffer;
    register int divisor;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = scratch.text;
        divisor = 100;
        *(int*)text_buffer = 0;
        *(int*)(text_buffer + 4) = 0;
        text_buffer[8] = 0;
        ++item_total;
        ++item_index;

        scratch.money[0] = amount / divisor;
        scratch.money[1] = amount % divisor;
        wvsprintfA(
            text_buffer,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            text_buffer);

        total += amount;
    } while (item_total < item_totals + 7);

    divisor = 100;
    scratch.money[0] = total / divisor;
    scratch.money[1] = total % divisor;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260603_VolatileClearWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    register char* text_buffer;
    register int divisor;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = scratch.text;
        divisor = 100;
        ++item_total;
        ++item_index;
        *(volatile int*)text_buffer = 0;
        *(volatile int*)(text_buffer + 4) = 0;
        *(volatile char*)(text_buffer + 8) = 0;

        scratch.money[0] = amount / divisor;
        scratch.money[1] = amount % divisor;
        wvsprintfA(
            text_buffer,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            text_buffer);

        total += amount;
    } while (item_total < item_totals + 7);

    divisor = 100;
    scratch.money[0] = total / divisor;
    scratch.money[1] = total % divisor;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260604_MoneyBaseTextWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    register char* text_buffer;
    register int divisor;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = (char*)(scratch.money + 2);
        divisor = 100;
        ++item_total;
        ++item_index;
        *(int*)text_buffer = 0;
        *(int*)(text_buffer + 4) = 0;
        text_buffer[8] = 0;

        scratch.money[0] = amount / divisor;
        scratch.money[1] = amount % divisor;
        wvsprintfA(
            text_buffer,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            text_buffer);

        total += amount;
    } while (item_total < item_totals + 7);

    divisor = 100;
    scratch.money[0] = total / divisor;
    scratch.money[1] = total % divisor;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260604_TextIntPointerWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    register int* text_words;
    register int divisor;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_words = (int*)scratch.text;
        divisor = 100;
        ++item_total;
        ++item_index;
        text_words[0] = 0;
        text_words[1] = 0;
        *(char*)(text_words + 2) = 0;

        scratch.money[0] = amount / divisor;
        scratch.money[1] = amount % divisor;
        wvsprintfA(
            (char*)text_words,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            (char*)text_words);

        total += amount;
    } while (item_total < item_totals + 7);

    divisor = 100;
    scratch.money[0] = total / divisor;
    scratch.money[1] = total % divisor;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260604_VoidTextPointerWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    register void* text_buffer;
    register int divisor;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = scratch.text;
        divisor = 100;
        ++item_total;
        ++item_index;
        *(int*)text_buffer = 0;
        *(int*)((char*)text_buffer + 4) = 0;
        *((char*)text_buffer + 8) = 0;

        scratch.money[0] = amount / divisor;
        scratch.money[1] = amount % divisor;
        wvsprintfA(
            (char*)text_buffer,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            (char*)text_buffer);

        total += amount;
    } while (item_total < item_totals + 7);

    divisor = 100;
    scratch.money[0] = total / divisor;
    scratch.money[1] = total % divisor;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260604_CommaClearWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    register char* text_buffer;
    register int divisor;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = scratch.text;
        divisor = 100;
        ++item_total;
        ++item_index;

        scratch.money[0] =
            (*(int*)text_buffer = 0,
             *(int*)(text_buffer + 4) = 0,
             text_buffer[8] = 0,
             amount / divisor);
        scratch.money[1] = amount % divisor;
        wvsprintfA(
            text_buffer,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            text_buffer);

        total += amount;
    } while (item_total < item_totals + 7);

    divisor = 100;
    scratch.money[0] = total / divisor;
    scratch.money[1] = total % divisor;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

#pragma optimize("", on)

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260603_DefaultOptWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    char* text_buffer;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = scratch.text;
        ++item_total;
        ++item_index;
        *(int*)text_buffer = 0;
        *(int*)(text_buffer + 4) = 0;
        text_buffer[8] = 0;

        scratch.money[0] = amount / 100;
        scratch.money[1] = amount % 100;
        wvsprintfA(
            text_buffer,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            text_buffer);

        total += amount;
    } while (item_total < item_totals + 7);

    scratch.money[0] = total / 100;
    scratch.money[1] = total % 100;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

#pragma optimize("s", on)
#pragma optimize("t", off)

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260603_SizeOptWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260603 scratch;
    int total;
    register int item_index;
    register int* item_total;
    char* text_buffer;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                dialog,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index == 7) {
                *item_total = (int)quantity * 100;
            } else {
                *item_total =
                    ((g_generalStorePriceTable_00409560_20260603[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = scratch.text;
        ++item_total;
        ++item_index;
        *(int*)text_buffer = 0;
        *(int*)(text_buffer + 4) = 0;
        text_buffer[8] = 0;

        scratch.money[0] = amount / 100;
        scratch.money[1] = amount % 100;
        wvsprintfA(
            text_buffer,
            g_storeCurrencyFormat_00409560_20260603,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            text_buffer);

        total += amount;
    } while (item_total < item_totals + 7);

    scratch.money[0] = total / 100;
    scratch.money[1] = total % 100;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260603,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

#pragma optimize("s", off)
#pragma optimize("t", on)

#pragma optimize("", on)

#endif
