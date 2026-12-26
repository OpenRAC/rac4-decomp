#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void info_menu_init(void);
extern void info_menu_shutdown(void);
extern void info_menu_update(void);

s32 info_menu_screen_first_initialized_l00 = 0;
s32 info_menu_screen_second_initialized_l00 = 0;
s32 info_menu_screen_third_initialized_l00 = 0;
s32 info_menu_screen_fourth_initialized_l00 = 0;
extern u8 info_menu_screen_first_view[];
extern u8 info_menu_screen_second_view[];
extern u8 info_menu_screen_third_view[];
extern u8 info_menu_screen_fourth_view[];
extern WordTable4 info_menu_screen_table_level;

// On first use register the four blocks `info_menu_screen_first_view`, `info_menu_screen_second_view`, `info_menu_screen_third_view` and
// `info_menu_screen_fourth_view` through `gui_screen_init` (with the callbacks `info_menu_init`,
// `info_menu_shutdown`, `info_menu_update`), each guarded by its own flag, then return word
// index of the table `info_menu_screen_table_level`.
s32 info_menu_screen_get_level(s32 index) {
    WordTable4 copy;
    if (info_menu_screen_first_initialized_l00 == 0) {
        gui_screen_init(info_menu_screen_first_view, (void *)info_menu_init, (void *)info_menu_shutdown,
                      (void *)info_menu_update, 0, 0);
        info_menu_screen_first_initialized_l00 = 1;
    }
    if (info_menu_screen_second_initialized_l00 == 0) {
        gui_screen_init(info_menu_screen_second_view, (void *)info_menu_init, (void *)info_menu_shutdown,
                      (void *)info_menu_update, 0, 0);
        info_menu_screen_second_initialized_l00 = 1;
    }
    if (info_menu_screen_third_initialized_l00 == 0) {
        gui_screen_init(info_menu_screen_third_view, (void *)info_menu_init, (void *)info_menu_shutdown,
                      (void *)info_menu_update, 0, 0);
        info_menu_screen_third_initialized_l00 = 1;
    }
    if (info_menu_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(info_menu_screen_fourth_view, (void *)info_menu_init, (void *)info_menu_shutdown,
                      (void *)info_menu_update, 0, 0);
        info_menu_screen_fourth_initialized_l00 = 1;
    }
    copy = info_menu_screen_table_level;
    return copy.f0[index];
}
