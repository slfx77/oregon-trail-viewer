// Isolated recovery candidates for OtRecalculateGeneralStoreTotals @ 0x00409560.
//
// Keep this TU disabled by default. Enable locally with
// /DOTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260602_WIP=1 when diffing.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#ifndef OTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260602_WIP
#define OTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260602_WIP 0
#endif

#if OTWIN_ENABLE_RECALCULATE_GENERAL_STORE_TOTALS_20260602_WIP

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
extern "C" int DAT_00439d08[7] = {0};
extern "C" const char g_storeCurrencyFormat_00409560[] = "%4d.%02d";

struct StoreTotalFormatScratch_00409560 {
    int money[2];
    char text[9];
    char pad[3];
};

static __inline int OtGeneralStoreItemTotal_00409560(
    int item_index,
    short quantity)
{
    int scaled_price =
        (DAT_00439d08[(short)item_index] *
            (int)*(short*)(DAT_0043a094 + 4)) / 100;
    return scaled_price * (int)quantity;
}

#pragma optimize("s", off)
#pragma optimize("t", on)

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260602_GhidraWip(void* dialog)
{
    int total;
    int dollars;
    int cents;
    char text[9];
    int translated;
    int item_totals[7];
    int* item_total;
    int item_index;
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
                *item_total = OtGeneralStoreItemTotal_00409560(
                    item_index,
                    quantity);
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
                *item_total = OtGeneralStoreItemTotal_00409560(
                    item_index,
                    quantity);
            }
        }

        amount = *item_total;
        ++item_total;
        text[0] = 0;
        text[1] = 0;
        text[2] = 0;
        text[3] = 0;
        text[4] = 0;
        text[5] = 0;
        text[6] = 0;
        text[7] = 0;
        text[8] = 0;

        dollars = amount / 100;
        cents = amount % 100;
        wvsprintfA(text, g_storeCurrencyFormat_00409560, (char*)&dollars);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x622),
            text);

        total += amount;
        ++item_index;
    } while (item_total < item_totals + 7);

    dollars = total / 100;
    cents = total % 100;
    wvsprintfA(text, g_storeCurrencyFormat_00409560, (char*)&dollars);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260602_RegisterWip(void* dialog)
{
    int total;
    int dollars;
    int cents;
    char text[9];
    int translated;
    int item_totals[7];
    register int* item_total;
    register int item_index;
    register void* owner;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;
    owner = dialog;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                owner,
                item_index + 0x604,
                &translated,
                0) * 0x14);
        } else {
            quantity = (short)GetDlgItemInt(
                owner,
                item_index + 0x604,
                &translated,
                0);
        }

        if ((short)item_index == 7) {
            *item_total = (int)quantity * 100;
        } else {
            *item_total = OtGeneralStoreItemTotal_00409560(
                item_index,
                quantity);
        }

        amount = *item_total;
        ++item_total;
        text[0] = 0;
        text[1] = 0;
        text[2] = 0;
        text[3] = 0;
        text[4] = 0;
        text[5] = 0;
        text[6] = 0;
        text[7] = 0;
        text[8] = 0;

        dollars = amount / 100;
        cents = amount % 100;
        wvsprintfA(text, g_storeCurrencyFormat_00409560, (char*)&dollars);
        SetWindowTextA(
            GetDlgItem(owner, item_index + 0x622),
            text);

        total += amount;
        ++item_index;
    } while (item_total < item_totals + 7);

    dollars = total / 100;
    cents = total % 100;
    wvsprintfA(text, g_storeCurrencyFormat_00409560, (char*)&dollars);
    SetWindowTextA(GetDlgItem(owner, 0x62d), text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260602_InlineWip(void* dialog)
{
    int total;
    int dollars;
    int cents;
    char text[9];
    int translated;
    int item_totals[7];
    register int* item_total;
    register int item_index;
    register void* owner;
    int amount;
    short quantity;

    total = 0;
    item_total = item_totals;
    item_index = 0;
    owner = dialog;

    do {
        if (item_total == item_totals + 2) {
            quantity = (short)((short)GetDlgItemInt(
                owner,
                item_index + 0x604,
                &translated,
                0) * 0x14);
            if ((short)item_index != 7) {
                *item_total =
                    ((DAT_00439d08[(short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            } else {
                *item_total = (int)quantity * 100;
            }
        } else {
            quantity = (short)GetDlgItemInt(
                owner,
                item_index + 0x604,
                &translated,
                0);
            if ((short)item_index != 7) {
                *item_total =
                    ((DAT_00439d08[(short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            } else {
                *item_total = (int)quantity * 100;
            }
        }

        amount = *item_total;
        ++item_total;
        text[0] = 0;
        text[1] = 0;
        text[2] = 0;
        text[3] = 0;
        text[4] = 0;
        text[5] = 0;
        text[6] = 0;
        text[7] = 0;
        text[8] = 0;

        dollars = amount / 100;
        cents = amount % 100;
        wvsprintfA(text, g_storeCurrencyFormat_00409560, (char*)&dollars);
        SetWindowTextA(
            GetDlgItem(owner, item_index + 0x622),
            text);

        total += amount;
        ++item_index;
    } while (item_total < item_totals + 7);

    dollars = total / 100;
    cents = total % 100;
    wvsprintfA(text, g_storeCurrencyFormat_00409560, (char*)&dollars);
    SetWindowTextA(GetDlgItem(owner, 0x62d), text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260602_LayoutWip(void* dialog)
{
    int item_totals[7];
    int translated;
    char text[9];
    int money[2];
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
                    ((DAT_00439d08[(short)item_index] *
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
                    ((DAT_00439d08[(short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        ++item_total;
        *(int*)(text + 0) = 0;
        *(int*)(text + 4) = 0;
        text[8] = 0;

        money[0] = amount / 100;
        money[1] = amount % 100;
        wvsprintfA(text, g_storeCurrencyFormat_00409560, (char*)money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x622),
            text);

        total += amount;
        ++item_index;
    } while (item_total < item_totals + 7);

    money[0] = total / 100;
    money[1] = total % 100;
    wvsprintfA(text, g_storeCurrencyFormat_00409560, (char*)money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260602_PointerFirstWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    char text[9];
    int money[2];
    int total;
    register int* item_total;
    register int item_index;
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
                    ((DAT_00439d08[(short)item_index] *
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
                    ((DAT_00439d08[(short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        ++item_total;
        *(int*)(text + 0) = 0;
        *(int*)(text + 4) = 0;
        text[8] = 0;

        money[0] = amount / 100;
        money[1] = amount % 100;
        wvsprintfA(text, g_storeCurrencyFormat_00409560, (char*)money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x622),
            text);

        total += amount;
        ++item_index;
    } while (item_total < item_totals + 7);

    money[0] = total / 100;
    money[1] = total % 100;
    wvsprintfA(text, g_storeCurrencyFormat_00409560, (char*)money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260602_MoneyFirstWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    int money[2];
    char text[9];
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
                    ((DAT_00439d08[(short)item_index] *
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
                    ((DAT_00439d08[(short)item_index] *
                        (int)*(short*)(DAT_0043a094 + 4)) / 100) *
                    (int)quantity;
            }
        }

        amount = *item_total;
        text_buffer = text;
        ++item_total;
        ++item_index;
        *(int*)(text_buffer + 0) = 0;
        *(int*)(text_buffer + 4) = 0;
        text_buffer[8] = 0;

        money[0] = amount / 100;
        money[1] = amount % 100;
        wvsprintfA(text_buffer, g_storeCurrencyFormat_00409560, (char*)money);
        SetWindowTextA(
            GetDlgItem(dialog, item_index + 0x621),
            text_buffer);

        total += amount;
    } while (item_total < item_totals + 7);

    money[0] = total / 100;
    money[1] = total % 100;
    wvsprintfA(text, g_storeCurrencyFormat_00409560, (char*)money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260602_StructWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560 scratch;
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
                    ((DAT_00439d08[(short)item_index] *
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
                    ((DAT_00439d08[(short)item_index] *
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
            g_storeCurrencyFormat_00409560,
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
        g_storeCurrencyFormat_00409560,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

extern "C" void __cdecl
OtRecalculateGeneralStoreTotals_00009560_20260602_TextRegisterWip(
    void* dialog)
{
    int item_totals[7];
    int translated;
    StoreTotalFormatScratch_00409560 scratch;
    int total;
    register int item_index;
    register int* item_total;
    register char* text_buffer;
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
                    ((DAT_00439d08[(short)item_index] *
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
                    ((DAT_00439d08[(short)item_index] *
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
            g_storeCurrencyFormat_00409560,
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
        g_storeCurrencyFormat_00409560,
        (char*)scratch.money);
    SetWindowTextA(GetDlgItem(dialog, 0x62d), scratch.text);
}

#pragma optimize("", on)

#endif
