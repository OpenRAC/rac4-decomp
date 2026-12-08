/* PAL near miss.
 * BYTES 50/272 (19 words differ).
 * Both positive-count checks agree. The list and count register setup differs.
 * The PAL pair identifies the frontbin row-builder call at 004E6870.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_004C9988 nonmatching/pal/game/func_004C9988.c --diff
 */

#include "pal/resident_selection_menu.h"

typedef struct {
    s32 f0, f4;
    u8 pad8[5];
    u8 fD;
    u8 padE[10];
} ClearRow;

typedef struct {
    u8 pad0[0x34];
    ClearRow *f34;
    u8 pad38[0x18];
    s32 f50, f54;
} ClearList;

typedef struct {
    u8 unknown0[12];
    u8 dirty;
    u8 unknownD[11];
} SelectionRow;

typedef struct {
    u8 unknown0[0x34];
    SelectionRow *rows;
    u8 unknown38[12];
    s32 (*validate)(s32);
    u8 unknown48[8];
    s32 count, selected;
    u32 flags;
} SelectionList;

extern void func_004A1170(ClearList *list);
extern s32 func_004E6F70(void *rows, s32 max, s32 flags, s32 mode);
extern void func_004A1440(void *list, s32 row, s32 slot);
extern void func_004A1240(SelectionList *list, s32 index);
extern void func_0049C290(s32 slot, s32 count);

/* Refills the menu list and clamps the restored selection. */
void func_004C9988(void)
{
    PalSelectionList *list = &D_0030E494;
    u8 *entry = (u8 *)((u32)list - 0xF00U);
    s32 selected = list->index;
    s32 count;

    func_004A1170((ClearList *)list);
    count = func_004E6F70(entry, 0x40, ((const u8 *)((u32)list + 0x94U))[0], 0);
    if (count > 0) {
        s32 last = count - 1;
        s32 i;

        for (i = 0; i < count; ++i) {
            func_004A1440(list, (s32)entry, -1);
            entry += 0x24;
        }

        if (last < selected)
            selected = last;
        func_004A1240((SelectionList *)&D_0030E494, selected < 0 ? 0 : selected);
        func_0049C290(0, 1);
    } else {
        func_0049C290(0, 0);
    }

    D_0030D188.dirty = (D_0030D188.dirty & ~1) | 2;
}
