#include "common.h"
#include "names/levels.h"

/* PAL donor: src/pal/overlays/l00_multiplayer_menu/ui/screens/L00_00728D00.c (4400fd65). */
typedef struct {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x50];
    void *f58;
} MenuItem;

typedef struct {
    u8 pad00[0xB0];
    MenuItem *fB0[(0x230 - 0xB0) / 4];
    s32 f230;
    u8 pad234[0x10];
} Menu;
extern s32 mp_screen_set_selection(Menu *, s32, s32);


typedef struct {
    u8 pad00[0x20];
    s32 (*setState)(MenuItem *, s32, s32);
} Methods;

typedef struct {
    Menu menu;
    u8 pad244[0x24];
    s32 member_count;
} ButtonMenu;

extern s32 func_L00_007647B0(s32);

/* On left or right input, swaps which of the two groups of buttons is enabled, moves the focus
   to the matching button and plays a sound. Returns 1 when it switches. */
s32 func_L00_00724B90(ButtonMenu *screen, s32 input) {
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
            func_L00_007647B0(0xA1);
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
            func_L00_007647B0(0xA1);
            return 1;
        }
    }
    return 0;
}
