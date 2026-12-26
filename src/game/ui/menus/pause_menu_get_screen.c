#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void gui_screen_init(void *, void *, void *, void *, void *, void *);
s32 pause_menu_screen_initialized = 0;
extern void * pause_menu_screen[];
extern void pause_menu_start();
extern void pause_menu_screen_update();
extern void pause_menu_screen_exit();
extern void func_004D33A0();
extern void func_004D3398();

/* Initialize and return pointer to `pause_menu_screen` structure */
void *pause_menu_get_screen(void) {
    if (pause_menu_screen_initialized == 0) {
        gui_screen_init(&pause_menu_screen, &pause_menu_start, &pause_menu_screen_exit, &pause_menu_screen_update, (void *)((u32)&func_004D33A0), 0);
        pause_menu_screen_initialized = 1;
    }
    return &pause_menu_screen;
}
