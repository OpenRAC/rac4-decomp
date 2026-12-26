#include "l00_menu_choices.h"
#include "names/levels.h"
extern void mp_screen_start_widgets(PalMultiplayerMenu *menu);
extern s32 mp_screen_set_selection(PalMultiplayerMenu *menu, s32 index, s32 reason);

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x1C];
    u8 flags[20];
    s32 f274;
    u8 f278;
} Menu;

extern void *mp_eight_toggle_screen_string(s32);
extern s32 mp_eight_toggle_screen_flag_index(s32);

/* Sets up the eight-option screen: creates 21 choices and colors each option entry lit or gray
   by the flag byte that `mp_eight_toggle_screen_flag_index` maps it to. */
void mp_eight_toggle_screen_refresh(Menu *menu) {
    s32 i;
    menu->f278 = 0;

    palMenuInitChoices(&menu->base, 21);

    menu->base.fB0[5]->f58->f20(menu->base.fB0[5], 4, 0);
    menu->base.fB0[6]->f58->f20(menu->base.fB0[6], 4, 0);
    menu->base.fB0[7]->f58->f20(menu->base.fB0[7], 4, 0);
    menu->base.fB0[8]->f58->f20(menu->base.fB0[8], 4, 0);
    mp_screen_start_widgets(&menu->base);
    palMenuChoiceMethods(menu->base.fB0[0])->set_text(menu->base.fB0[0], (s32)mp_eight_toggle_screen_string(0));
    for (i = 0; i < 8; i++) {
        if (menu->flags[mp_eight_toggle_screen_flag_index(i)])
            palMenuChoiceMethods(menu->base.fB0[i + 1])
                ->setColor(menu->base.fB0[i + 1], ee_rgb(158, 171, 182) | ee_alpha(112));
        else
            palMenuChoiceMethods(menu->base.fB0[i + 1])
                ->setColor(menu->base.fB0[i + 1], ee_rgb(64, 64, 64) | ee_alpha(128));
    }
    menu->f274 = 0;
    mp_screen_set_selection(&menu->base, 1, 0);
}
