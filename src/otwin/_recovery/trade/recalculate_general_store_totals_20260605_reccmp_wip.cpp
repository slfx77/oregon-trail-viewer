// Isolated recovery probes for OtRecalculateGeneralStoreTotals @ 0x00409560.
//
// Disabled by default. Enable locally with:
// /DOTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260605_RECCMP_PROBES=1

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260605_RECCMP_PROBES
#define OTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260605_RECCMP_PROBES 0
#endif

#if OTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260605_RECCMP_PROBES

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
extern "C" int g_generalStorePriceTable_00409560_20260605[7] = {0};
extern "C" const char g_storeCurrencyFormat_00409560_20260605[] = "%4d.%02d";

struct StoreTotalFormatScratch_00409560_20260605 {
    int money[2];
    char text[9];
    char pad[3];
};

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260605_TextAddressRegisterWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260605 scratch;
    int total;
    register int item_index;
    register int* item_total;
    register int text_address;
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
                    ((g_generalStorePriceTable_00409560_20260605[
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
                    ((g_generalStorePriceTable_00409560_20260605[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_address = (int)scratch.text;
        divisor = 100;
        ++item_total;
        ++item_index;
        *(int*)text_address = 0;
        *(int*)(text_address + 4) = 0;
        *(char*)(text_address + 8) = 0;

        scratch.money[0] = amount / divisor;
        scratch.money[1] = amount % divisor;
        wvsprintfA(
            (char*)text_address,
            g_storeCurrencyFormat_00409560_20260605,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            (char*)text_address);

        total += amount;
    } while (item_total < item_totals + 7);

    divisor = 100;
    scratch.money[0] = total / divisor;
    scratch.money[1] = total % divisor;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260605,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260605_TextAddressClearOnlyWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260605 scratch;
    int total;
    register int item_index;
    register int* item_total;
    register int text_address;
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
                    ((g_generalStorePriceTable_00409560_20260605[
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
                    ((g_generalStorePriceTable_00409560_20260605[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_address = (int)scratch.text;
        divisor = 100;
        ++item_total;
        ++item_index;
        *(int*)text_address = 0;
        *(int*)(text_address + 4) = 0;
        *(char*)(text_address + 8) = 0;

        scratch.money[0] = amount / divisor;
        scratch.money[1] = amount % divisor;
        wvsprintfA(
            scratch.text,
            g_storeCurrencyFormat_00409560_20260605,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            scratch.text);

        total += amount;
    } while (item_total < item_totals + 7);

    divisor = 100;
    scratch.money[0] = total / divisor;
    scratch.money[1] = total % divisor;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260605,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260605_TextRelativeLimitWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260605 scratch;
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
                    ((g_generalStorePriceTable_00409560_20260605[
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
                    ((g_generalStorePriceTable_00409560_20260605[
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
            g_storeCurrencyFormat_00409560_20260605,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            text_buffer);

        total += amount;
    } while (item_total < (int*)(scratch.text + 0x2c));

    divisor = 100;
    scratch.money[0] = total / divisor;
    scratch.money[1] = total % divisor;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260605,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260605_TextAddressRelativeLimitWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560_20260605 scratch;
    int total;
    register int item_index;
    register int* item_total;
    register int text_address;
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
                    ((g_generalStorePriceTable_00409560_20260605[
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
                    ((g_generalStorePriceTable_00409560_20260605[
                          (short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_address = (int)scratch.text;
        divisor = 100;
        ++item_total;
        ++item_index;
        *(int*)text_address = 0;
        *(int*)(text_address + 4) = 0;
        *(char*)(text_address + 8) = 0;

        scratch.money[0] = amount / divisor;
        scratch.money[1] = amount % divisor;
        wvsprintfA(
            scratch.text,
            g_storeCurrencyFormat_00409560_20260605,
            (char*)scratch.money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            scratch.text);

        total += amount;
    } while (item_total < (int*)(text_address + 0x2c));

    divisor = 100;
    scratch.money[0] = total / divisor;
    scratch.money[1] = total % divisor;
    wvsprintfA(
        scratch.text,
        g_storeCurrencyFormat_00409560_20260605,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

#pragma optimize("", on)

#endif
