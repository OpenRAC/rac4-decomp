/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_take_menu_button(s32 a0);
void ui_menu_back(s32 a0);
void small_gallery_menu_exit(void);
void small_gallery_menu_move(s32 a0);
s32 gui_context_current(void);

/* Reads the menu button and runs the back, list movement or exit action of the 7-entry picture
   screen. */
void small_gallery_menu_handle_input(void) {
    s32 player;
    s32 temp_v0;
    s32 direction;

    direction = 0;
    player = gui_context_current();
    temp_v0 = ui_take_menu_button(6);
    switch (temp_v0) {
    case 2:
        ui_menu_back(player);
        return;
    case 7:
        direction = 1;
        /* fallthrough */
    case 8:
        small_gallery_menu_move(direction);
        break;
    case 13:
        small_gallery_menu_exit();
        break;
    }
}
