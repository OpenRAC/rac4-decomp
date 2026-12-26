#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void options_menu_enter(void);
extern void options_menu_leave(void);
extern void options_menu_update(void);

s32 options_menu_first_screen_level_initialized = 0;
s32 options_menu_second_screen_level_initialized = 0;
s32 options_menu_third_screen_level_initialized = 0;
s32 options_menu_fourth_screen_level_initialized = 0;
extern u8 options_menu_screen_first_view[];
extern u8 options_menu_screen_second_view[];
extern u8 options_menu_screen_third_view[];
extern u8 options_menu_screen_fourth_view[];
extern WordTable4 options_menu_screen_table_level;

// On first use register the four blocks `options_menu_screen_first_view`, `options_menu_screen_second_view`, `options_menu_screen_third_view` and
// `options_menu_screen_fourth_view` through `gui_screen_init` (with the callbacks `options_menu_enter`,
// `options_menu_leave`, `options_menu_update`), each guarded by its own flag, then return word
// index of the table `options_menu_screen_table_level`.
s32 options_menu_screen_get_level(s32 index) {
    WordTable4 copy;
    if (options_menu_first_screen_level_initialized == 0) {
        gui_screen_init(options_menu_screen_first_view, (void *)options_menu_enter, (void *)options_menu_leave,
                      (void *)options_menu_update, 0, 0);
        options_menu_first_screen_level_initialized = 1;
    }
    if (options_menu_second_screen_level_initialized == 0) {
        gui_screen_init(options_menu_screen_second_view, (void *)options_menu_enter, (void *)options_menu_leave,
                      (void *)options_menu_update, 0, 0);
        options_menu_second_screen_level_initialized = 1;
    }
    if (options_menu_third_screen_level_initialized == 0) {
        gui_screen_init(options_menu_screen_third_view, (void *)options_menu_enter, (void *)options_menu_leave,
                      (void *)options_menu_update, 0, 0);
        options_menu_third_screen_level_initialized = 1;
    }
    if (options_menu_fourth_screen_level_initialized == 0) {
        gui_screen_init(options_menu_screen_fourth_view, (void *)options_menu_enter, (void *)options_menu_leave,
                      (void *)options_menu_update, 0, 0);
        options_menu_fourth_screen_level_initialized = 1;
    }
    copy = options_menu_screen_table_level;
    return copy.f0[index];
}
