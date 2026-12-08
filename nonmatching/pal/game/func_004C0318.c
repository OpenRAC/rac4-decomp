/* PAL near miss.
 * BYTES 39/360 (19 words differ).
 * The count and flags use different registers and the scan test takes a different path.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_004C0318 nonmatching/pal/game/func_004C0318.c --diff
 */

#include "pal/resident_selection_menu.h"

extern s32 func_004BFA60(u32 kind);
extern s32 func_004C0CD0(s32 level);
extern s32 func_004C0DD0(s32 level);
extern s32 func_004C0E80(u32 group);
extern s32 func_004C0F78(u32 group);
extern s32 func_00505B20(void);
extern s32 D_0021DE98;
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern s32 D_0021F218;
extern u8 D_0030B358[];

static inline PalSelectionItem *item_at(PalSelectionList *list, s32 index)
{
    if (index < 0) {
        index = list->index;
        if (index < 0)
            return NULL;
    }
    return (PalSelectionItem *)((u32)list->items + (u32)index * sizeof(*list->items));
}

/* Finds an item matching the level or the selected group. */
s32 func_004C0318(void)
{
    s32 result = -1;
    s32 first = 1;
    u8 *page = (u8 *)((u32)D_0030B358 + (u32)func_00505B20() * 0x258U);
    s32 group = func_004BFA60(D_0021F218);
    s32 have;
    s32 need;
    PalSelectionList *list;

    if (group == -1) {
        need = func_004C0DD0(D_0021DE98);
        have = func_004C0CD0(D_0021DE98);
    } else {
        need = func_004C0F78(group);
        have = func_004C0E80(group);
    }

    list = (PalSelectionList *)(page + 0x1EC);
    if (have >= need)
        return result;
    {
        s32 index = 0;
        s32 count = list->count;

        if (count > 0) {
            s32 alternate = D_0021EE58;
            s32 mode = D_0021EE54;
            s32 level = D_0021DE98;

            do {
                PalSelectionData *data = item_at(list, index)->data;

                if (data->count == 0) {
                    s32 value = data->other;
                    if (mode == 0)
                        value = alternate == 1 ? (s32)((u32)value + 0x14U) : value;
                    result = value == level ? index : result;
                } else if (data->other == group && first) {
                    result = index;
                    first = 0;
                }
                ++index;
            } while (index < count);
        }
    }
    return result;
}

/* December 8 PAL follow-up.
 * BYTES 39/360 (19 words differ).
 * The best run reproduced the retained candidate. Outer positive guards produced 352 or 356
 * bytes and did not recover the shared result epilogue. Verify the two state load positions
 * and the D_0030B358 mappings before landing.
 */

/* Reproduce: python3 tools/check_func.py --version pal func_004C0318 nonmatching/pal/game/func_004C0318.c --diff */
