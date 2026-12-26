#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void results_menu_init(void);
extern void results_menu_shutdown(void);
extern void results_menu_update(void);

s32 results_menu_screen_first_initialized = 0;
s32 results_menu_screen_second_initialized = 0;
s32 results_menu_screen_third_initialized = 0;
s32 results_menu_screen_fourth_initialized = 0;
extern u8 results_menu_first_screen[];
extern u8 results_menu_second_screen[];
extern u8 results_menu_third_screen[];
extern u8 results_menu_fourth_screen[];
extern WordTable4 results_menu_screen_table;

// On first use register the four blocks `results_menu_first_screen`, `results_menu_second_screen`, `results_menu_third_screen` and
// `results_menu_fourth_screen` through `gui_screen_init` (with the callbacks `results_menu_init`,
// `results_menu_shutdown`, `results_menu_update`), each guarded by its own flag, then return word
// index of the table `results_menu_screen_table`.
s32 results_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (results_menu_screen_first_initialized == 0) {
        gui_screen_init(results_menu_first_screen, (void *)results_menu_init, (void *)results_menu_shutdown,
                      (void *)results_menu_update, 0, 0);
        results_menu_screen_first_initialized = 1;
    }
    if (results_menu_screen_second_initialized == 0) {
        gui_screen_init(results_menu_second_screen, (void *)results_menu_init, (void *)results_menu_shutdown,
                      (void *)results_menu_update, 0, 0);
        results_menu_screen_second_initialized = 1;
    }
    if (results_menu_screen_third_initialized == 0) {
        gui_screen_init(results_menu_third_screen, (void *)results_menu_init, (void *)results_menu_shutdown,
                      (void *)results_menu_update, 0, 0);
        results_menu_screen_third_initialized = 1;
    }
    if (results_menu_screen_fourth_initialized == 0) {
        gui_screen_init(results_menu_fourth_screen, (void *)results_menu_init, (void *)results_menu_shutdown,
                      (void *)results_menu_update, 0, 0);
        results_menu_screen_fourth_initialized = 1;
    }
    copy = results_menu_screen_table;
    return copy.f0[index];
}
