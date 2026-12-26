#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char skin_menu_screen[];
extern char skin_menu_screen_enter_level[];
extern char skin_menu_screen_exit_level[];
extern char skin_menu_screen_update_level[];

s32 skin_menu_screen_initialized_l00 = 0;

/* Initialize the referenced object once and return it. */
void *skin_menu_screen_get_level(void) {
    if (skin_menu_screen_initialized_l00 == 0) {
        gui_screen_init((s32 *)skin_menu_screen, (s32)skin_menu_screen_enter_level, (s32)skin_menu_screen_exit_level, (s32)skin_menu_screen_update_level, 0, 0);
        skin_menu_screen_initialized_l00 = 1;
    }
    return skin_menu_screen;
}
