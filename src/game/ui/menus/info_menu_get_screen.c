#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void info_menu_init(void);
extern void info_menu_shutdown(void);
extern void info_menu_update(void);

s32 info_menu_screen_first_initialized = 0;
s32 info_menu_screen_second_initialized = 0;
s32 info_menu_screen_third_initialized = 0;
s32 info_menu_screen_fourth_initialized = 0;
extern u8 info_menu_first_screen[];
extern u8 info_menu_second_screen[];
extern u8 info_menu_third_screen[];
extern u8 info_menu_fourth_screen[];
extern WordTable4 info_menu_screen_table;

// On first use register the four blocks `info_menu_first_screen`, `info_menu_second_screen`, `info_menu_third_screen` and
// `info_menu_fourth_screen` through `gui_screen_init` (with the callbacks `info_menu_init`,
// `info_menu_shutdown`, `info_menu_update`), each guarded by its own flag, then return word
// index of the table `info_menu_screen_table`.
s32 info_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (info_menu_screen_first_initialized == 0) {
        gui_screen_init(info_menu_first_screen, (void *)info_menu_init, (void *)info_menu_shutdown,
                      (void *)info_menu_update, 0, 0);
        info_menu_screen_first_initialized = 1;
    }
    if (info_menu_screen_second_initialized == 0) {
        gui_screen_init(info_menu_second_screen, (void *)info_menu_init, (void *)info_menu_shutdown,
                      (void *)info_menu_update, 0, 0);
        info_menu_screen_second_initialized = 1;
    }
    if (info_menu_screen_third_initialized == 0) {
        gui_screen_init(info_menu_third_screen, (void *)info_menu_init, (void *)info_menu_shutdown,
                      (void *)info_menu_update, 0, 0);
        info_menu_screen_third_initialized = 1;
    }
    if (info_menu_screen_fourth_initialized == 0) {
        gui_screen_init(info_menu_fourth_screen, (void *)info_menu_init, (void *)info_menu_shutdown,
                      (void *)info_menu_update, 0, 0);
        info_menu_screen_fourth_initialized = 1;
    }
    copy = info_menu_screen_table;
    return copy.f0[index];
}
