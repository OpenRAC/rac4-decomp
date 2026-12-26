#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void options_menu_enter(void);
extern void options_menu_leave(void);
extern void options_menu_update(void);

s32 options_menu_first_screen_initialized = 0;
s32 options_menu_second_screen_initialized = 0;
s32 options_menu_third_screen_initialized = 0;
s32 options_menu_fourth_screen_initialized = 0;
extern u8 options_menu_first_screen[];
extern u8 options_menu_second_screen[];
extern u8 options_menu_third_screen[];
extern u8 options_menu_fourth_screen[];
extern WordTable4 options_menu_screens;

// On first use register the four blocks `options_menu_first_screen`, `options_menu_second_screen`, `options_menu_third_screen` and
// `options_menu_fourth_screen` through `gui_screen_init` (with the callbacks `options_menu_enter`,
// `options_menu_leave`, `options_menu_update`), each guarded by its own flag, then return word
// index of the table `options_menu_screens`.
s32 options_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (options_menu_first_screen_initialized == 0) {
        gui_screen_init(options_menu_first_screen, (void *)options_menu_enter, (void *)options_menu_leave,
                      (void *)options_menu_update, 0, 0);
        options_menu_first_screen_initialized = 1;
    }
    if (options_menu_second_screen_initialized == 0) {
        gui_screen_init(options_menu_second_screen, (void *)options_menu_enter, (void *)options_menu_leave,
                      (void *)options_menu_update, 0, 0);
        options_menu_second_screen_initialized = 1;
    }
    if (options_menu_third_screen_initialized == 0) {
        gui_screen_init(options_menu_third_screen, (void *)options_menu_enter, (void *)options_menu_leave,
                      (void *)options_menu_update, 0, 0);
        options_menu_third_screen_initialized = 1;
    }
    if (options_menu_fourth_screen_initialized == 0) {
        gui_screen_init(options_menu_fourth_screen, (void *)options_menu_enter, (void *)options_menu_leave,
                      (void *)options_menu_update, 0, 0);
        options_menu_fourth_screen_initialized = 1;
    }
    copy = options_menu_screens;
    return copy.f0[index];
}
