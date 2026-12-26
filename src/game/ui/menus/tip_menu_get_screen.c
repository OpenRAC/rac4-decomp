#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void tip_menu_open(void);
extern void tip_menu_unload(void);
extern void tip_menu_update(void);

s32 tip_menu_first_screen_initialized = 0;
s32 tip_menu_second_screen_initialized = 0;
s32 tip_menu_third_screen_initialized = 0;
s32 tip_menu_fourth_screen_initialized = 0;
extern u8 tip_menu_first_screen[];
extern u8 tip_menu_second_screen[];
extern u8 tip_menu_third_screen[];
extern u8 tip_menu_fourth_screen[];
extern WordTable4 tip_menu_screen_table;

// On first use register the four blocks `tip_menu_first_screen`, `tip_menu_second_screen`, `tip_menu_third_screen` and
// `tip_menu_fourth_screen` through `gui_screen_init` (with the callbacks `tip_menu_open`,
// `tip_menu_unload`, `tip_menu_update`), each guarded by its own flag, then return word
// index of the table `tip_menu_screen_table`.
s32 tip_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (tip_menu_first_screen_initialized == 0) {
        gui_screen_init(tip_menu_first_screen, (void *)tip_menu_open, (void *)tip_menu_unload,
                      (void *)tip_menu_update, 0, 0);
        tip_menu_first_screen_initialized = 1;
    }
    if (tip_menu_second_screen_initialized == 0) {
        gui_screen_init(tip_menu_second_screen, (void *)tip_menu_open, (void *)tip_menu_unload,
                      (void *)tip_menu_update, 0, 0);
        tip_menu_second_screen_initialized = 1;
    }
    if (tip_menu_third_screen_initialized == 0) {
        gui_screen_init(tip_menu_third_screen, (void *)tip_menu_open, (void *)tip_menu_unload,
                      (void *)tip_menu_update, 0, 0);
        tip_menu_third_screen_initialized = 1;
    }
    if (tip_menu_fourth_screen_initialized == 0) {
        gui_screen_init(tip_menu_fourth_screen, (void *)tip_menu_open, (void *)tip_menu_unload,
                      (void *)tip_menu_update, 0, 0);
        tip_menu_fourth_screen_initialized = 1;
    }
    copy = tip_menu_screen_table;
    return copy.f0[index];
}
