#include "pal/multiplayer_menu_items.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x20];
    s32 (*setState)(PalMenuItem *, s32, s32);
} Methods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x24];
    s32 member_count;
} ButtonMenu;

extern s32 mp_menu_play_sound(s32);

/* On left or right input, swaps which of the two groups of buttons is enabled, moves the focus
   to the matching button and plays a sound. Returns 1 when it switches. */
s32 mp_clan_leader_screen_switch_buttons(ButtonMenu *screen, s32 input)
{
    if (input == 3 || input == 4) {
        switch (screen->menu.f230) {
        case 3:
        case 10:
        case 11:
        case 12:
        case 13:
            ((Methods *)screen->menu.fB0[3]->f58)->setState(screen->menu.fB0[3], screen->member_count > 0 ? 2 : 3, 0);
            ((Methods *)screen->menu.fB0[10]->f58)->setState(screen->menu.fB0[10], 2, 0);
            if (screen->menu.fB0[11]->f4 != 3) {
                ((Methods *)screen->menu.fB0[11]->f58)->setState(screen->menu.fB0[11], 2, 0);
            }
            ((Methods *)screen->menu.fB0[12]->f58)->setState(screen->menu.fB0[12], 2, 0);
            ((Methods *)screen->menu.fB0[13]->f58)->setState(screen->menu.fB0[13], 2, 0);
            ((Methods *)screen->menu.fB0[14]->f58)->setState(screen->menu.fB0[14], 4, 0);
            ((Methods *)screen->menu.fB0[15]->f58)->setState(screen->menu.fB0[15], 4, 0);
            if (screen->menu.f230 == 13) {
                mp_screen_set_selection(&screen->menu, 15, 0);
            } else {
                mp_screen_set_selection(&screen->menu, 14, 0);
            }
            mp_menu_play_sound(0xA1);
            return 1;
        case 14:
        case 15:
            ((Methods *)screen->menu.fB0[3]->f58)->setState(screen->menu.fB0[3], screen->member_count > 0 ? 4 : 3, 0);
            ((Methods *)screen->menu.fB0[10]->f58)->setState(screen->menu.fB0[10], 4, 0);
            if (screen->menu.fB0[11]->f4 != 3) {
                ((Methods *)screen->menu.fB0[11]->f58)->setState(screen->menu.fB0[11], 4, 0);
            }
            ((Methods *)screen->menu.fB0[12]->f58)->setState(screen->menu.fB0[12], 4, 0);
            ((Methods *)screen->menu.fB0[13]->f58)->setState(screen->menu.fB0[13], 4, 0);
            ((Methods *)screen->menu.fB0[14]->f58)->setState(screen->menu.fB0[14], 2, 0);
            ((Methods *)screen->menu.fB0[15]->f58)->setState(screen->menu.fB0[15], 2, 0);
            if (screen->menu.f230 == 14) {
                mp_screen_set_selection(&screen->menu, 12, 0);
            } else {
                mp_screen_set_selection(&screen->menu, 13, 0);
            }
            mp_menu_play_sound(0xA1);
            return 1;
        }
    }
    return 0;
}
