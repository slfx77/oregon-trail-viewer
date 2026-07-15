// Pure C++ recovery candidate for hunt sprite-slot removal.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct HuntSpriteSlot_00412ea0_PureWip {
    char reserved_00[0x1e];
    short active;
};

struct HuntSpriteList_00412ea0_PureWip {
    char reserved_000[0x17c];
    HuntSpriteSlot_00412ea0_PureWip* slots[20];

    void OtRemoveHuntSpriteSlot_00412ea0_PureWip(volatile int slot_index);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

/**
 * Purpose: compact one hunt sprite slot from the ordered table and recycle the
 * removed sprite as the inactive tail entry.
 *
 * Parameters:
 * - slot_index: zero-based active sprite slot index to remove.
 */
void HuntSpriteList_00412ea0_PureWip::OtRemoveHuntSpriteSlot_00412ea0_PureWip(
    volatile int slot_index)
{
    register int slot = slot_index;
    register HuntSpriteSlot_00412ea0_PureWip* removed = slots[slot];

    while (slot < 19) {
        slots[slot] = slots[slot + 1];
        ++slot;
    }

    slots[slot] = removed;
    removed->active = 0;
}

#pragma optimize("", on)
