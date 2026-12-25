/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/ui/screens/L00_0071F4F8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/multiplayer_menu_items.h"
#include "names/levels.h"

extern s32 mp_screen_validate_selection(PalMultiplayerMenu *menu);
extern void func_00476080(s32 *, f32, f32);
extern void func_L00_005E64A8(s32);

s32 D_L00_00220E54 = 0;
u8 D_L00_00220D90 = 0;

/* Call each entry's close handler, refresh the selection, and reset the fade state. */
void func_L00_0071B3C8(PalMultiplayerMenu *menu) {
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
    D_L00_00220D90 = 0;
    menu->f238 = 0xFFFFFFFFu;
}
