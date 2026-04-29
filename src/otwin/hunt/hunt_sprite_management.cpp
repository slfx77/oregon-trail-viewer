// Focused hunt-sprite exact-to-semantic conversion trials.

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error "This match-candidate file must be compiled with 32-bit MSVC."
#endif

#pragma pack(push, 1)
struct HuntSpriteSlot_00412ea0_41pct {
    char reserved_00[0x1e];
    short active;
};

struct HuntSpriteList_00412ea0_41pct {
    char reserved_000[0x17c];
    HuntSpriteSlot_00412ea0_41pct* slots[20];

    void OtRemoveHuntSpriteSlotAlt1_00412ea0_41pct(int slot_index);
    void OtRemoveHuntSpriteSlotAlt2_00412ea0_41pct(int slot_index);
    void OtRemoveHuntSpriteSlotAlt3_00412ea0_41pct(int slot_index);
    void OtRemoveHuntSpriteSlotAlt4_00412ea0_41pct(int slot_index);
    void OtRemoveHuntSpriteSlotAlt5_00412ea0_41pct(int slot_index);
    void OtRemoveHuntSpriteSlotAlt6_00412ea0_41pct(int slot_index);
    void OtRemoveHuntSpriteSlotAlt7_00412ea0_41pct(int slot_index);
    void OtRemoveHuntSpriteSlotAlt8_00412ea0_41pct(int slot_index);
};
#pragma pack(pop)

#pragma optimize("s", off)
#pragma optimize("t", on)

/**
 * Purpose: remove one active hunt sprite slot by compacting later slot-table entries
 * and marking the removed sprite inactive.
 *
 * Parameters:
 * - slot_index: zero-based slot-table index to remove from the active hunt sprite list.
 */
void HuntSpriteList_00412ea0_41pct::OtRemoveHuntSpriteSlotAlt1_00412ea0_41pct(
    int slot_index)
{
    register int slot = slot_index;
    HuntSpriteSlot_00412ea0_41pct** cursor = &slots[slot];
    register HuntSpriteSlot_00412ea0_41pct* removed = *cursor;

    if (slot < 19) {
        int remaining = 19 - slot;
        slot += remaining;
        do {
            register HuntSpriteSlot_00412ea0_41pct* next_slot = cursor[1];
            ++cursor;
            --remaining;
            cursor[-1] = next_slot;
        } while (remaining != 0);
    }

    slots[slot] = removed;
    removed->active = 0;
}

/**
 * Purpose: alternate cursor-shaped trial for removing a hunt sprite slot while
 * preserving the removed sprite pointer for the final inactive mark.
 *
 * Parameters:
 * - slot_index: zero-based slot-table index to compact out of the active list.
 */
void HuntSpriteList_00412ea0_41pct::OtRemoveHuntSpriteSlotAlt2_00412ea0_41pct(
    int slot_index)
{
    register int slot = slot_index;
    register HuntSpriteSlot_00412ea0_41pct** cursor = &slots[slot];
    register HuntSpriteSlot_00412ea0_41pct* removed = *cursor;

    if (slot < 19) {
        int remaining = 19 - slot;
        slot = 19;
        do {
            register HuntSpriteSlot_00412ea0_41pct* next_slot = cursor[1];
            cursor[0] = next_slot;
            ++cursor;
            --remaining;
        } while (remaining != 0);
    }

    slots[slot] = removed;
    removed->active = 0;
}

/**
 * Purpose: compact one hunt sprite slot out of the active draw-order table and
 * place the removed sprite at the tail as inactive.
 *
 * Parameters:
 * - slot_index: zero-based active slot index being removed.
 */
void HuntSpriteList_00412ea0_41pct::OtRemoveHuntSpriteSlotAlt3_00412ea0_41pct(
    int slot_index)
{
    register int slot = slot_index;
    HuntSpriteSlot_00412ea0_41pct** cursor = &slots[slot];
    register HuntSpriteSlot_00412ea0_41pct* removed = cursor[0];

    if (slot < 19) {
        register int remaining = 19 - slot;
        slot += remaining;
        do {
            cursor[0] = cursor[1];
            ++cursor;
            --remaining;
        } while (remaining != 0);
    }

    slots[slot] = removed;
    removed->active = 0;
}

/**
 * Purpose: remove a hunt sprite slot while keeping the original slot index as the
 * long-lived table index for the tail write.
 *
 * Parameters:
 * - slot_index: zero-based active slot index being removed from the ordered slot table.
 */
void HuntSpriteList_00412ea0_41pct::OtRemoveHuntSpriteSlotAlt4_00412ea0_41pct(
    int slot_index)
{
    HuntSpriteSlot_00412ea0_41pct** cursor = &slots[slot_index];
    register HuntSpriteSlot_00412ea0_41pct* removed = *cursor;

    if (slot_index < 19) {
        int remaining = 19 - slot_index;
        slot_index += remaining;
        do {
            register HuntSpriteSlot_00412ea0_41pct* next_slot = cursor[1];
            ++cursor;
            --remaining;
            cursor[-1] = next_slot;
        } while (remaining != 0);
    }

    slots[slot_index] = removed;
    removed->active = 0;
}

/**
 * Purpose: compact the hunt sprite slot table using a cursor and explicit remaining
 * count, then mark the removed slot inactive.
 *
 * Parameters:
 * - slot_index: zero-based slot index to remove and later reuse as the final tail index.
 */
void HuntSpriteList_00412ea0_41pct::OtRemoveHuntSpriteSlotAlt5_00412ea0_41pct(
    int slot_index)
{
    HuntSpriteSlot_00412ea0_41pct** cursor = &slots[slot_index];
    HuntSpriteSlot_00412ea0_41pct* removed = *cursor;

    if (slot_index < 19) {
        int remaining = 19 - slot_index;
        slot_index += remaining;
        do {
            HuntSpriteSlot_00412ea0_41pct* next_slot = cursor[1];
            ++cursor;
            --remaining;
            cursor[-1] = next_slot;
        } while (remaining != 0);
    }

    slots[slot_index] = removed;
    removed->active = 0;
}

/**
 * Purpose: remove an active hunt sprite slot and shift all later slot pointers down
 * using the same slot count expression as the recovered original logic.
 *
 * Parameters:
 * - slot_index: zero-based active sprite slot index to remove.
 */
void HuntSpriteList_00412ea0_41pct::OtRemoveHuntSpriteSlotAlt6_00412ea0_41pct(
    int slot_index)
{
    int slot = slot_index;
    HuntSpriteSlot_00412ea0_41pct* removed = slots[slot];

    if (slot < 19) {
        int remaining = 19 - slot;
        slot += remaining;
        HuntSpriteSlot_00412ea0_41pct** cursor = &slots[slot - remaining];
        do {
            *cursor = cursor[1];
            ++cursor;
            --remaining;
        } while (remaining != 0);
    }

    slots[slot] = removed;
    removed->active = 0;
}

/**
 * Purpose: compact one hunt sprite slot out of the ordered table while using a
 * pre-incremented cursor for the copy loop.
 *
 * Parameters:
 * - slot_index: zero-based active sprite slot index to remove.
 */
void HuntSpriteList_00412ea0_41pct::OtRemoveHuntSpriteSlotAlt7_00412ea0_41pct(
    int slot_index)
{
    int slot = slot_index;
    HuntSpriteSlot_00412ea0_41pct** cursor = &slots[slot];
    HuntSpriteSlot_00412ea0_41pct* removed = cursor[0];

    if (slot < 19) {
        int remaining = 19 - slot;
        slot += remaining;
        do {
            ++cursor;
            cursor[-1] = cursor[0];
            --remaining;
        } while (remaining != 0);
    }

    slots[slot] = removed;
    removed->active = 0;
}

/**
 * Purpose: remove a sprite slot from the active hunt draw-order table and move the
 * removed sprite to the inactive tail slot.
 *
 * Parameters:
 * - slot_index: zero-based active sprite slot index to remove.
 */
void HuntSpriteList_00412ea0_41pct::OtRemoveHuntSpriteSlotAlt8_00412ea0_41pct(
    int slot_index)
{
    int slot = slot_index;
    HuntSpriteSlot_00412ea0_41pct* removed = slots[slot];

    if (slot < 19) {
        int remaining = 19 - slot;
        HuntSpriteSlot_00412ea0_41pct** cursor = &slots[slot];
        slot += remaining;
        while (remaining != 0) {
            cursor[0] = cursor[1];
            ++cursor;
            --remaining;
        }
    }

    slots[slot] = removed;
    removed->active = 0;
}

#pragma optimize("", on)
