#include "l00_menu_choices.h"
#include "names/levels.h"
extern void mp_screen_start_widgets(PalMultiplayerMenu *menu);
extern s32 mp_screen_set_selection(PalMultiplayerMenu *menu, s32 index, s32 reason);

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x1C];
    s32 flags[4];
    s32 f270;
    u8 f274;
} Menu;

extern s32 mp_four_toggle_screen_string(s32);
extern s32 mp_screen_first_selectable(PalMultiplayerMenu *);

/* Sets up the four-option screen: creates 17 choices and colors each of the four option entries
   by its flag, lit when on, gray when off, and gray and disabled when -1. */
s32 mp_four_toggle_screen_refresh(Menu *menu) {
    s32 i;
    menu->f274 = 0;

    palMenuInitChoices(&menu->base, 17);

    mp_screen_start_widgets(&menu->base);
    palMenuChoiceMethods(menu->base.fB0[0])->set_text(menu->base.fB0[0], mp_four_toggle_screen_string(0));
    for (i = 0; i < 4; i++) {
        if (menu->flags[i] == -1) {
            menu->base.fB0[i + 1]->f58->f20(menu->base.fB0[i + 1], 3, 0);
            palMenuChoiceMethods(menu->base.fB0[i + 1])
                ->setColor(menu->base.fB0[i + 1], ee_rgb(64, 64, 64) | ee_alpha(128));
        } else if (menu->flags[i])
            palMenuChoiceMethods(menu->base.fB0[i + 1])
                ->setColor(menu->base.fB0[i + 1], ee_rgb(158, 171, 182) | ee_alpha(112));
        else
            palMenuChoiceMethods(menu->base.fB0[i + 1])
                ->setColor(menu->base.fB0[i + 1], ee_rgb(64, 64, 64) | ee_alpha(128));
    }
    i = mp_screen_set_selection(&menu->base, mp_screen_first_selectable(&menu->base), 0);
    menu->f270 = menu->base.f230 - 1;
    return i;
}
