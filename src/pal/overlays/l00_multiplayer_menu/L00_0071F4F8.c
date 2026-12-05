#include "pal/multiplayer_menu_items.h"

extern s32 func_L00_0071B9B0(PalMultiplayerMenu *menu);
extern void func_00476080(s32 *, f32, f32);
extern void func_L00_005E64A8(s32);

s32 D_L00_00220E54 = 0;
u8 D_L00_00220E58 = 0;

/* Call each entry's close handler, refresh the selection, and reset the fade state. */
void func_L00_0071F230(PalMultiplayerMenu *menu) {
    s32 i;
    s32 index;
    PalMenuItem *item;

    for (i = 0; i < menu->fAC; i++) {
        menu->fB0[i]->f58->f10(menu->fB0[i]);
    }
    func_L00_0071B9B0(menu);
    index = menu->f230;
    if (index >= 0) {
        item = menu->fB0[index];
        item->f58->f20(item, 5, 0);
    }
    D_L00_00220E58 = 0;
    menu->f238 = 0xFFFFFFFFu;
}

void func_L00_0071F4F8(PalMultiplayerMenu *menu) {
    s32 i;

    if (menu->fC != NULL) {
        menu->fC->f58->f1C(menu->fC);
    }
    if (D_L00_00220E58 != 0) {
        func_00476080(&D_L00_00220E54, 0.0f, 0.0779220834f);
    } else {
        func_00476080(&D_L00_00220E54, 1.0f, 0.0779220834f);
    }
    for (i = 0; i < menu->fAC; i++) {
        menu->fB0[i]->f58->f1C(menu->fB0[i]);
    }
}

s32 func_L00_0071F750(PalMultiplayerMenu *menu, s32 index, s32 reason) {
    s32 previous = menu->f230;

    if (previous >= 0) {
        PalMenuItem *item = menu->fB0[previous];
        if (item->f4 >= 4) {
            item->f58->f20(item, 4, 0);
        }
    }

    menu->f230 = index;
    if (index >= 0) {
        PalMenuItem *item = menu->fB0[index];
        if (item->f4 >= 4) {
            item->f58->f20(item, 5, reason);
        } else {
            menu->f230 = -1;
        }
    }

    func_L00_005E64A8(1);
    return previous;
}
