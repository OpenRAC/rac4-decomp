/* SIZE ours 472 / disc 484. The row-label and rank paths use a different branch and register layout. */
/* cflags: -mno-split-addresses */
/* venv/Scripts/python.exe -B tools/check_func.py --version us func_004BCC40 nonmatching/game/func_004BCC40.c --diff */
#include "common.h"

typedef struct {
    s32 f0, f4, kind, label;
} Type1;

typedef struct {
    s32 f0, f4;
    Type1 *item;
} Type2;

typedef struct {
    u8 pad0[0x54];
    s32 selection;
} Type3;

typedef struct {
    u8 pad0[9];
    u8 available, rank;
    u8 padB;
} Type4;

typedef struct {
    Type4 entries[64];
    u8 pad300[4];
} Type5;

extern Type5 D_001F87F0[];
extern s32 D_0021F930;
extern s32 func_004A1A60(s32 *, s32);
extern u32 func_0045E038(s32);
extern void func_00505238(s32, u32);
extern void func_00504F68(s32, s32);
extern s32 func_0054AB78(s32);
extern s32 func_0054AB08(s32, s32);
extern void *func_0054A998(s32);
extern void func_00505328(s32, u32);
extern void func_004BCE98(s32 *, s32, s32);

/* Update a row's label, selection color, and rank indicators. */
void func_004BCC40(Type3 *menu, Type2 *row, s32 index)
{
    s32 available = 0;
    s32 rank = 0;
    Type1 *item = row->item;
    s32 *cells = &row->f4;

    if (item->kind == 1) {
        s32 label = func_004A1A60(cells, 9);
        func_00505238(label, func_0045E038(item->label));
        func_00504F68(func_004A1A60(cells, 9), 1);
        func_00504F68(func_004A1A60(cells, 3), 0);
        func_00504F68(func_004A1A60(cells, 2), 0);
    } else {
        s32 level = func_0054AB78(D_0021F930);
        s32 *record = func_0054A998(func_0054AB08(level, item->f4));
        s32 label = func_004A1A60(cells, 3);
        Type4 *entry;

        func_00505238(label, func_0045E038(record[2]));
        entry = &D_001F87F0[(level - 1) % 20].entries[item->f4];
        available = entry->available != 0;
        if (available)
            rank = entry->rank;
    }

    if (index == menu->selection)
        func_00505328(func_004A1A60(cells, 3), 0x80D0D0D0);
    else
        func_00505328(func_004A1A60(cells, 3), 0x80808080);
    func_004BCE98(&row->f0, available, rank);
}
