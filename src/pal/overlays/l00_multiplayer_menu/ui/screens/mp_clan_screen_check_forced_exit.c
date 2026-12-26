#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
typedef struct {
    u8 pad[0x108];
    u8 *item;
    u8 gap[12];
    int state, action;
} Menu;
extern u8 *D_L00_002234A4;
extern Menu *D_L00_00220DD4;
extern char mp_clan_empty_label_l00[];
extern char *text_get(int);
extern int mp_menu_show_message_box(Menu *, char *, char *, int, int, int, int, f32);
/* Checks whether the clan screen must be left: handles a pending leave flag, a disabled profile
   or a profile without a clan by requesting another page or showing a message. Returns 1 when it
   did, otherwise 0. */
int mp_clan_screen_check_forced_exit(u8 *screen) {
    u8 *profile = *(u8 **)(D_L00_002234A4 + 60);
    Menu *menu = D_L00_00220DD4;
    u8 *modal, *open_modal;
    if (screen[0x390]) {
        modal = menu->item;
        open_modal = NULL;
        if (modal)
            open_modal = (modal[168] ^ 1) ? NULL : modal;
        if (!open_modal) {
            screen[0x390] = 0;
            menu->state = 27;
            return 1;
        }
    }
    if (profile[48]) {
        modal = menu->item;
        open_modal = NULL;
        if (modal)
            open_modal = (modal[168] ^ 1) ? NULL : modal;
        if (!open_modal)
            menu->action = 8;
        return 1;
    }
    if (*(int *)profile < 0) {
        modal = menu->item;
        open_modal = NULL;
        if (modal)
            open_modal = (modal[168] ^ 1) ? NULL : modal;
        if (!open_modal) {
            mp_menu_show_message_box(menu, text_get(0x1732), mp_clan_empty_label_l00, 4, 0, 0, 0, 0.6f);
            menu->state = 42;
        }
        return 1;
    }
    return 0;
}
