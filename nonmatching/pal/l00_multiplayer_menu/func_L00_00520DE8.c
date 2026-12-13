/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 4/236 (2 words differ).
 * First differing words at +0xB8, +0xC0.
 * Review the function boundary.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00520DE8 nonmatching/pal/l00_multiplayer_menu/func_L00_00520DE8.c --diff
 */
#include "common.h"
typedef struct {
    s32 a, b;
} Entry;
typedef struct {
    s32 pad, count, unk;
    Entry **entries;
} List;
s32 func_L00_00520DE8(List *list, s32 a, s32 b, s32 *cursor, Entry **out, s32 flags) {
    s32 n, start, i, foundA, foundB;
    Entry *item;
    if (!list || !list->count) {
    fail:
        *out = NULL;
        return 1;
    }
    start = cursor ? *cursor : 0;
    if (start > list->count)
        start = list->count - 1;
    foundA = !a;
    foundB = !b;
    i = start;
    do {
        if (foundA || foundB)
            break;
        if (i >= list->count) {
            if (!(flags & 4))
                break;
            i = 0;
            flags &= ~4;
        }
        item = list->entries[i];
        if (a == item->a && b == item->b) {
            foundA = foundB = 1;
            break;
        }
        i++;
    } while (i != start);
    if (foundA && foundB) {
        *out = list->entries[i];
        if (cursor)
            *cursor = i + 1;
        return 0;
    }
    goto fail;
}
