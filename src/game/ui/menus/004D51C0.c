#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 unknown0[0x54];
    s32 selected;
    u8 unknown58[8];
} List;

typedef struct {
    u8 rows[0x40][0x24];
    u8 unknown900[0x600];
    List list;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    u8 unknown8[0x404];
} Type2;

extern Type1 D_0031BDC4;
extern Type2 shop_menu;
extern void func_004A1170(List *list);
extern s32 func_004E6048(void *rows, s32 max, s32 a2, s32 a3);
extern void ui_list_insert_row(void *list, s32 row, s32 slot);
extern void ui_list_set_selected(List *list, s32 index);
extern void func_0049C290(s32 param, s32 count);

/* Refills the list from up to 0x40 rows of 0x24 bytes, restores the clamped selection, and marks the state dirty. */
void func_004D51C0(void) {
    List *list = &D_0031BDC4.list;
    s32 selected = list->selected;
    s32 count;
    s32 i;

    func_004A1170(list);
    count = func_004E6048(D_0031BDC4.rows, 0x40, 1, 0);
    if (count > 0) {
        for (i = 0; i < count; i++) {
            ui_list_insert_row(&D_0031BDC4.list, (s32)D_0031BDC4.rows[i], -1);
        }
        if (count - 1 < selected) {
            selected = count - 1;
        }
        ui_list_set_selected(&D_0031BDC4.list, selected < 0 ? 0 : selected);
        func_0049C290(0, 1);
    } else {
        func_0049C290(0, 0);
    }
    shop_menu.f4 = (shop_menu.f4 & ~1) | 2;
}
