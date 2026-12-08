/* PAL near miss.
 * SIZE ours 388 / disc 384.
 * Register allocation and the two stride induction variables differ.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_004C0708 nonmatching/pal/game/func_004C0708.c --diff
 */

#include "pal/resident_selection_menu.h"

extern u8 D_0030B358[];
extern s32 D_0021F218;
extern s32 D_0021DE98;

extern s32 func_004BF020(s32);
extern s32 func_004BFA60(u32);
extern s32 func_00505B20(void);

static inline PalSelectionItem *item_at(PalSelectionList *list, s32 index)
{
    if (index < 0)
        return pal_selected_item(list);
    return &list->items[index];
}

/* Selects the first eligible item or the last item in the mapped group. */
s32 func_004C0708(void)
{
    u8 *page = (u8 *)((u32)D_0030B358 + (u32)func_00505B20() * 0x258U);
    s32 group = func_004BFA60(D_0021F218);
    s32 result = -1;
    s32 mode = D_0021DE98;
    s32 predicate;
    PalSelectionList *list;
    s32 count;
    s32 index;

    if (mode != 1 && mode != 0x15)
        return result;
    predicate = func_004BF020(group);
    list = (PalSelectionList *)(page + 0x1EC);
    if (predicate != 0) {
        s32 searching = 1;

        count = list->count;
        for (index = 0; index < count; ++index) {
            PalSelectionData *data = item_at(list, index)->data;
            const u8 *flags = (const u8 *)data;

            if (flags[2] != 0 && flags[0] == 0 && searching) {
                result = index;
                searching = 0;
            }
        }
        return result;
    }

    count = list->count;
    for (index = 0; index < count; ++index) {
        PalSelectionData *data = item_at(list, index)->data;

        if (data->count == 1) {
            result = (data->other ^ group) == 0 ? index : result;
        }
    }
    return result;
}

/* December 8 PAL follow-up.
 * SIZE ours 388 / disc 384.
 * Moving result initialization and testing a positive mode guard ties the retained body.
 * Indexed byte offsets reduce the two scans to 368 bytes. Retail keeps the cursor fallback and
 * multiplies the slot width inside the iteration. The active lists and payloads must be valid
 * in both accepted modes.
 */

/* Reproduce: python3 tools/check_func.py --version pal func_004C0708 nonmatching/pal/game/func_004C0708.c --diff */
