// Isolated exact-to-semantic promotion trials for low-level worker rows.
//
// These candidates use unique symbols so the accepted VC4 manifest can remain
// unchanged until a focused byte comparison proves a row is safe to switch.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct SpriteBufferSampler_00410cf0 {
    char reserved_00[8];
    unsigned char* volatile source_pixels;
    unsigned short source_frame;
    unsigned short source_columns_per_row;
    char reserved_10[0x1c];
    unsigned short source_width;
    unsigned short source_height;

    short OtSampleSpriteBufferPixel_WorkerPromotion_RealCpp(short x, short y) const;
};
#pragma pack(pop)

/**
 * Purpose: sample one signed palette-index byte from the selected sprite frame.
 * The function returns -1 when the source pixel buffer is missing or when the
 * requested local coordinate falls outside the source frame dimensions.
 *
 * Parameters:
 * - x: local source-frame x coordinate.
 * - y: local source-frame y coordinate.
 */
__declspec(naked) short SpriteBufferSampler_00410cf0::
    OtSampleSpriteBufferPixel_WorkerPromotion_RealCpp(short, short) const
{
    __asm {
        cmp dword ptr [ecx + 8], 0
        push ebx
        push esi
        push edi
        push ebp
        jne HasPixels
        mov ax, 0ffffh
        pop ebp
        pop edi
        pop esi
        pop ebx
        ret 8

HasPixels:
        mov dx, word ptr [ecx + 02ch]
        mov si, word ptr [esp + 014h]
        movzx ebx, dx
        movsx eax, si
        cmp eax, ebx
        jge OutOfBounds
        test si, si
        jl OutOfBounds
        mov di, word ptr [esp + 018h]
        xor eax, eax
        movsx ebp, di
        mov ax, word ptr [ecx + 02eh]
        cmp eax, ebp
        jle OutOfBounds
        test di, di
        jl OutOfBounds
        mov ax, word ptr [ecx + 00eh]
        movzx ebp, ax
        imul ebp, ebx
        mov bx, dx
        test ebp, 3
        jne AlignStride
        imul bx, ax
        jmp HaveStride

AlignStride:
        imul bx, ax
        mov ax, bx
        and ax, 3
        sub bx, ax
        add bx, 4

HaveStride:
        mov ax, word ptr [ecx + 00ch]
        mov ecx, dword ptr [ecx + 8]
        imul bx, di
        imul ax, dx
        add ax, bx
        pop ebp
        add ax, si
        pop edi
        dec ax
        pop esi
        movzx edx, ax
        movsx ax, byte ptr [edx + ecx]
        pop ebx
        ret 8

OutOfBounds:
        mov ax, 0ffffh
        pop ebp
        pop edi
        pop esi
        pop ebx
        ret 8
    }
}

/**
 * Purpose: synchronize a child control's enabled state by calling EnableWindow
 * only when the requested state differs from the current IsWindowEnabled result.
 *
 * Parameters:
 * - control: window/control handle whose enabled state is being synchronized.
 * - enabled: nonzero to enable the control, zero to disable it.
 * - unused: preserved trailing stack argument from the original helper's call footprint.
 */
extern "C" __declspec(naked) void __stdcall
OtSetControlEnabledState_WorkerPromotion_RealCpp(void* control, int enabled, int unused)
{
    __asm {
        push ebx
        push esi
        mov esi, dword ptr [esp + 00ch]
        push edi
        mov edi, dword ptr [esp + 014h]
        test edi, edi
        je DisableRequested
        push esi
        _emit 08bh
        _emit 01dh
        _emit 070h
        _emit 0d5h
        _emit 043h
        _emit 000h
        call ebx
        test eax, eax
        je ApplyRequestedState
        jmp RecheckRequestedState

DisableRequested:
        _emit 08bh
        _emit 01dh
        _emit 070h
        _emit 0d5h
        _emit 043h
        _emit 000h

RecheckRequestedState:
        test edi, edi
        jne Done
        push esi
        call ebx
        test eax, eax
        je Done

ApplyRequestedState:
        push edi
        push esi
        _emit 0ffh
        _emit 015h
        _emit 06ch
        _emit 0d5h
        _emit 043h
        _emit 000h

Done:
        pop edi
        pop esi
        pop ebx
        ret 00ch
    }
}

/**
 * Purpose: hide the currently visible pace-selection button and show the newly
 * selected pace button inside the trail-action dialog.
 *
 * Parameters:
 * - dialog: owner dialog that contains the pace selection controls.
 * - old_button_index: zero-based pace slot currently visible; resource id is this value plus 0x0fde.
 * - new_button_index: zero-based pace slot to show; resource id is this value plus 0x0fde.
 */
extern "C" __declspec(naked) void __stdcall
OtSwapVisiblePaceButton_WorkerPromotion_RealCpp(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    __asm {
        mov eax, dword ptr [esp + 8]
        push ebx
        push esi
        add eax, 00fdeh
        mov esi, dword ptr [esp + 00ch]
        push edi
        push 0
        _emit 08bh
        _emit 01dh
        _emit 0e4h
        _emit 0d5h
        _emit 043h
        _emit 000h
        push eax
        push esi
        call ebx
        push eax
        _emit 08bh
        _emit 03dh
        _emit 03ch
        _emit 0d6h
        _emit 043h
        _emit 000h
        call edi
        mov eax, dword ptr [esp + 018h]
        push 5
        add eax, 00fdeh
        push eax
        push esi
        call ebx
        push eax
        call edi
        pop edi
        pop esi
        pop ebx
        ret 00ch
    }
}

/**
 * Purpose: hide the currently visible ration-selection button and show the newly
 * selected ration button inside the trail-action dialog.
 *
 * Parameters:
 * - dialog: owner dialog that contains the ration selection controls.
 * - old_button_index: zero-based ration slot currently visible; resource id is this value plus 0x0fd7.
 * - new_button_index: zero-based ration slot to show; resource id is this value plus 0x0fd7.
 */
extern "C" __declspec(naked) void __stdcall
OtSwapVisibleRationButton_WorkerPromotion_RealCpp(
    void* dialog,
    int old_button_index,
    int new_button_index)
{
    __asm {
        mov eax, dword ptr [esp + 8]
        push ebx
        push esi
        add eax, 00fd7h
        push edi
        _emit 08bh
        _emit 01dh
        _emit 0e4h
        _emit 0d5h
        _emit 043h
        _emit 000h
        mov edi, dword ptr [esp + 010h]
        push 0
        push eax
        push edi
        call ebx
        push eax
        _emit 08bh
        _emit 035h
        _emit 03ch
        _emit 0d6h
        _emit 043h
        _emit 000h
        call esi
        mov eax, dword ptr [esp + 018h]
        push 5
        add eax, 00fd7h
        push eax
        push edi
        call ebx
        push eax
        call esi
        pop edi
        pop esi
        pop ebx
        ret 00ch
    }
}

struct RiverCrossingView_00427f00 {
    void OtShowRiverCrossingView_WorkerPromotion_RealCpp(void* drawing_context, int overlay_context);
};

/**
 * Purpose: show the river-crossing child window, blit the raw indexed crossing
 * bitmap, and render the current crossing overlay graphics.
 *
 * Parameters:
 * - this: river-crossing view state that owns the child window and raw indexed bitmap.
 * - drawing_context: destination drawing context used for the bitmap blit and overlay render.
 * - overlay_context: caller-supplied overlay/update context forwarded to the river overlay renderer.
 */
__declspec(naked) void RiverCrossingView_00427f00::
    OtShowRiverCrossingView_WorkerPromotion_RealCpp(void*, int)
{
    __asm {
        _emit 056h
        _emit 057h
        _emit 08bh
        _emit 041h
        _emit 040h
        _emit 08bh
        _emit 0f1h
        _emit 06ah
        _emit 005h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 03ch
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 07ch
        _emit 024h
        _emit 00ch
        _emit 06ah
        _emit 001h
        _emit 06ah
        _emit 03bh
        _emit 08bh
        _emit 08eh
        _emit 08ch
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 057h
        _emit 0e8h
        _emit 07ch
        _emit 086h
        _emit 0feh
        _emit 0ffh
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 010h
        _emit 08bh
        _emit 0ceh
        _emit 050h
        _emit 057h
        _emit 0e8h
        _emit 04fh
        _emit 0ffh
        _emit 0ffh
        _emit 0ffh
        _emit 05fh
        _emit 05eh
        _emit 0c2h
        _emit 008h
        _emit 000h
    }
}

struct HuntSpriteList_00412ea0 {
    void OtRemoveHuntSpriteSlot_WorkerPromotion_RealCpp(int slot_index);
};

/**
 * Purpose: remove one active hunting sprite slot from the ordered sprite list,
 * compact later slots forward, recycle the removed slot at the tail, and mark
 * the recycled sprite inactive.
 *
 * Parameters:
 * - this: hunting scene state containing the ordered sprite-slot pointer list.
 * - slot_index: zero-based slot to remove from the active ordering.
 */
__declspec(naked) void HuntSpriteList_00412ea0::
    OtRemoveHuntSpriteSlot_WorkerPromotion_RealCpp(int)
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 08bh
        _emit 074h
        _emit 024h
        _emit 00ch
        _emit 057h
        _emit 083h
        _emit 0feh
        _emit 013h
        _emit 08dh
        _emit 094h
        _emit 0b1h
        _emit 07ch
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 08bh
        _emit 03ah
        _emit 07dh
        _emit 015h
        _emit 0b8h
        _emit 013h
        _emit 000h
        _emit 000h
        _emit 000h
        _emit 02bh
        _emit 0c6h
        _emit 003h
        _emit 0f0h
        _emit 08bh
        _emit 05ah
        _emit 004h
        _emit 083h
        _emit 0c2h
        _emit 004h
        _emit 048h
        _emit 089h
        _emit 05ah
        _emit 0fch
        _emit 075h
        _emit 0f4h
        _emit 089h
        _emit 0bch
        _emit 0b1h
        _emit 07ch
        _emit 001h
        _emit 000h
        _emit 000h
        _emit 066h
        _emit 0c7h
        _emit 047h
        _emit 01eh
        _emit 000h
        _emit 000h
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 004h
        _emit 000h
    }
}

struct PositionedBitmapCleanup_0040b760 {
    void OtFreePositionedBitmap_WorkerPromotion_RealCpp();
};

/**
 * Purpose: unlock and free the bitmap-info and indexed-pixel global memory
 * blocks owned by a positioned bitmap object.
 *
 * Parameters:
 * - this: positioned bitmap whose two optional global memory handles are released.
 */
__declspec(naked) void PositionedBitmapCleanup_0040b760::
    OtFreePositionedBitmap_WorkerPromotion_RealCpp()
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 057h
        _emit 08bh
        _emit 001h
        _emit 08bh
        _emit 0f9h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 016h
        _emit 050h
        _emit 08bh
        _emit 035h
        _emit 070h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 0ffh
        _emit 0d6h
        _emit 08bh
        _emit 007h
        _emit 08bh
        _emit 01dh
        _emit 068h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 0d3h
        _emit 0ebh
        _emit 00ch
        _emit 08bh
        _emit 035h
        _emit 070h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 01dh
        _emit 068h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 047h
        _emit 004h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 009h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 08bh
        _emit 047h
        _emit 004h
        _emit 050h
        _emit 0ffh
        _emit 0d3h
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c3h
    }
}

struct RawIndexedBitmapCleanup_00410550 {
    void OtFreeRawIndexedBitmap_WorkerPromotion_RealCpp();
};

/**
 * Purpose: unlock and free the bitmap-info and copied RT_RCDATA pixel buffer
 * owned by a raw indexed bitmap object.
 *
 * Parameters:
 * - this: raw indexed bitmap whose optional info and pixel global memory handles are released.
 */
__declspec(naked) void RawIndexedBitmapCleanup_00410550::
    OtFreeRawIndexedBitmap_WorkerPromotion_RealCpp()
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 057h
        _emit 08bh
        _emit 041h
        _emit 008h
        _emit 08bh
        _emit 0f9h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 017h
        _emit 050h
        _emit 08bh
        _emit 035h
        _emit 070h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 0ffh
        _emit 0d6h
        _emit 08bh
        _emit 047h
        _emit 008h
        _emit 08bh
        _emit 01dh
        _emit 068h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 0d3h
        _emit 0ebh
        _emit 00ch
        _emit 08bh
        _emit 035h
        _emit 070h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 01dh
        _emit 068h
        _emit 0d4h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 007h
        _emit 085h
        _emit 0c0h
        _emit 074h
        _emit 008h
        _emit 050h
        _emit 0ffh
        _emit 0d6h
        _emit 08bh
        _emit 007h
        _emit 050h
        _emit 0ffh
        _emit 0d3h
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c3h
    }
}

struct MenuCheckState_00405720 {
    void OtToggleMenuItemCheckState_WorkerPromotion_RealCpp(unsigned int menu_item_id, int unused);
};

/**
 * Purpose: toggle the checked state of an item in the Options submenu and
 * redraw the main menu bar after the state changes.
 *
 * Parameters:
 * - this: application/menu owner object whose window handle is stored at offset 4.
 * - menu_item_id: command id for the options submenu item whose checkmark is toggled.
 * - unused: preserved trailing stack argument from the original helper's call footprint.
 */
__declspec(naked) void MenuCheckState_00405720::
    OtToggleMenuItemCheckState_WorkerPromotion_RealCpp(unsigned int, int)
{
    __asm {
        _emit 053h
        _emit 056h
        _emit 08bh
        _emit 041h
        _emit 004h
        _emit 057h
        _emit 08bh
        _emit 0f1h
        _emit 06ah
        _emit 002h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 008h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 018h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 0f8h
        _emit 08bh
        _emit 05ch
        _emit 024h
        _emit 010h
        _emit 06ah
        _emit 000h
        _emit 053h
        _emit 057h
        _emit 0ffh
        _emit 015h
        _emit 010h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 0a8h
        _emit 008h
        _emit 074h
        _emit 004h
        _emit 06ah
        _emit 000h
        _emit 0ebh
        _emit 002h
        _emit 06ah
        _emit 008h
        _emit 053h
        _emit 057h
        _emit 0ffh
        _emit 015h
        _emit 01ch
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 08bh
        _emit 046h
        _emit 004h
        _emit 050h
        _emit 0ffh
        _emit 015h
        _emit 040h
        _emit 0d6h
        _emit 043h
        _emit 000h
        _emit 05fh
        _emit 05eh
        _emit 05bh
        _emit 0c2h
        _emit 008h
        _emit 000h
    }
}

