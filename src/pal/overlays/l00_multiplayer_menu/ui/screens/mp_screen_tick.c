#include "pal/multiplayer_menu_items.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 mp_screen_validate_selection(PalMultiplayerMenu *menu);
extern void math_approach(s32 *, f32, f32);
extern void func_L00_005E64A8(s32);

s32 D_L00_00220E54 = 0;
u8 D_L00_00220E58 = 0;

/* Call each entry's close handler, refresh the selection, and reset the fade state. */
void mp_screen_start_widgets(PalMultiplayerMenu *menu) {
    s32 i;
    s32 index;
    PalMenuItem *item;

    for (i = 0; i < menu->fAC; i++) {
        menu->fB0[i]->f58->f10(menu->fB0[i]);
    }
    mp_screen_validate_selection(menu);
    index = menu->f230;
    if (index >= 0) {
        item = menu->fB0[index];
        item->f58->f20(item, 5, 0);
    }
    D_L00_00220E58 = 0;
    menu->f238 = 0xFFFFFFFFu;
}

void mp_screen_tick(PalMultiplayerMenu *menu) {
    s32 i;

    if (menu->fC != NULL) {
        menu->fC->f58->f1C(menu->fC);
    }
    if (D_L00_00220E58 != 0) {
        math_approach(&D_L00_00220E54, 0.0f, 0.0779220834f);
    } else {
        math_approach(&D_L00_00220E54, 1.0f, 0.0779220834f);
    }
    for (i = 0; i < menu->fAC; i++) {
        menu->fB0[i]->f58->f1C(menu->fB0[i]);
    }
}

/* Moves the selection to slot `arg1`: the old widget goes to state 4 and the new one to state 5,
   or the selection becomes none if it cannot be selected. Returns the old slot and plays a
   sound. */
s32 mp_screen_set_selection(PalMultiplayerMenu *menu, s32 index, s32 reason) {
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
