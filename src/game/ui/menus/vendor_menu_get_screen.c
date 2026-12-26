#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char vendor_menu_screen[];
extern char vendor_menu_init[];
extern char vendor_menu_shutdown[];
extern char vendor_menu_update[];

s32 vendor_menu_screen_initialized = 0;

/* Initialize the referenced object once and return it. */
void *vendor_menu_get_screen(void) {
    if (vendor_menu_screen_initialized == 0) {
        gui_screen_init((s32 *)vendor_menu_screen, (s32)vendor_menu_init, (s32)vendor_menu_shutdown, (s32)vendor_menu_update, 0, 0);
        vendor_menu_screen_initialized = 1;
    }
    return vendor_menu_screen;
}
