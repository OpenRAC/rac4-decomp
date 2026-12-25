#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x24];
} TypeItem;

typedef struct {
    u8 pad0[0x54];
    s32 f54;
    u8 pad58[0x3C];
    u8 f94;
} TypeList;

typedef struct {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x404];
    TypeItem items[0x40];
    u8 padD0C[0x600];
    TypeList list;
} TypePanel;

extern void func_0049C290(s32 param, s32 count);
extern void func_004A1170(void *arg0);
extern void ui_list_set_selected(void *list, s32 index);
extern void ui_list_insert_row(void *arg0, s32 arg1, s32 arg2);
extern s32 func_004E6048(void *arg0, s32 arg1, s32 arg2, s32 arg3);

extern TypePanel D_30D188;

/* Rebuild the panel item list, clamping selection and updating status flags. */
void func_004C8B60(void)
{
    TypeList *l;
    s32 sel;
    s32 n;
    s32 i;

    l = &D_30D188.list;
    sel = l->f54;
    func_004A1170(l);
    n = func_004E6048(D_30D188.items, 0x40, l->f94, 0);
    if (n > 0) {
        for (i = 0; i < n; i++) {
            ui_list_insert_row(&D_30D188.list, (s32)&D_30D188.items[i], -1);
        }
        if (sel > n - 1) {
            sel = n - 1;
        }
        if (sel < 0) {
            sel = 0;
        }
        ui_list_set_selected(&D_30D188.list, sel);
        func_0049C290(0, 1);
    } else {
        func_0049C290(0, 0);
    }
    D_30D188.flags &= ~1;
    D_30D188.flags |= 2;
}
