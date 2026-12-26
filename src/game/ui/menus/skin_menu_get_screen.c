#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char skin_menu_screen[];
extern char skin_menu_init[];
extern char skin_menu_shutdown[];
extern char skin_menu_update[];

s32 skin_menu_screen_initialized = 0;

/* Initialize the referenced object once and return it. */
void *skin_menu_get_screen(void) {
    if (skin_menu_screen_initialized == 0) {
        gui_screen_init((s32 *)skin_menu_screen, (s32)skin_menu_init, (s32)skin_menu_shutdown, (s32)skin_menu_update, 0, 0);
        skin_menu_screen_initialized = 1;
    }
    return skin_menu_screen;
}
