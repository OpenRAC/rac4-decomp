/* cflags: -fno-strength-reduce -fno-expensive-optimizations */
/* PAL SCES_532.85 near miss.
 * SIZE ours 152 / disc 148. GCC duplicates the first slot's status test
 * instead of branching to the loop test, and schedules the exits differently.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0071F6B8 nonmatching/pal/l00_multiplayer_menu/func_L00_0071F6B8.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[4];
    s32 status;
} MenuRingEntry;

typedef struct {
    u8 pad00[0xAC];
    s32 count;
    MenuRingEntry *entries[0x60];
    s32 selected;
} MenuRing;

/* Search backward for the first ring entry whose status is at least 4. */
s32 func_L00_0071F6B8(MenuRing *ring, s32 start)
{
    s32 idx;
    s32 count;
    s32 i;
    s32 slot;
    MenuRingEntry **base;
    MenuRingEntry *entry;
    s32 result;

    idx = start;
    result = -1;
    if (idx == -1) {
        idx = ring->selected;
    }
    count = ring->count;
    if (idx == -1) {
        idx = 0;
    }
    i = 0;
    if (count <= 0) {
        return result;
    }
    base = ring->entries;
    slot = (idx - 1 + count) % count;
    entry = base[slot];
    while (entry->status < 4) {
        i++;
        if (i >= count) {
            return result;
        }
        slot = (idx - 1 - i + count) % count;
        entry = base[slot];
    }
    return slot;
}
