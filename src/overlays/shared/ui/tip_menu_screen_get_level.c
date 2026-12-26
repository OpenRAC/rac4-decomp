#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void tip_menu_open(void);
extern void tip_menu_unload(void);
extern void tip_menu_update(void);

s32 tip_menu_screen_first_initialized_l00 = 0;
s32 tip_menu_screen_second_initialized_l00 = 0;
s32 tip_menu_screen_third_initialized_l00 = 0;
s32 tip_menu_screen_fourth_initialized_l00 = 0;
extern u8 tip_menu_screen_first_view[];
extern u8 tip_menu_screen_second_view[];
extern u8 tip_menu_screen_third_view[];
extern u8 tip_menu_screen_fourth_view[];
extern WordTable4 tip_menu_screen_table_level;

// On first use register the four blocks `tip_menu_screen_first_view`, `tip_menu_screen_second_view`, `tip_menu_screen_third_view` and
// `tip_menu_screen_fourth_view` through `gui_screen_init` (with the callbacks `tip_menu_open`,
// `tip_menu_unload`, `tip_menu_update`), each guarded by its own flag, then return word
// index of the table `tip_menu_screen_table_level`.
s32 tip_menu_screen_get_level(s32 index) {
    WordTable4 copy;
    if (tip_menu_screen_first_initialized_l00 == 0) {
        gui_screen_init(tip_menu_screen_first_view, (void *)tip_menu_open, (void *)tip_menu_unload,
                      (void *)tip_menu_update, 0, 0);
        tip_menu_screen_first_initialized_l00 = 1;
    }
    if (tip_menu_screen_second_initialized_l00 == 0) {
        gui_screen_init(tip_menu_screen_second_view, (void *)tip_menu_open, (void *)tip_menu_unload,
                      (void *)tip_menu_update, 0, 0);
        tip_menu_screen_second_initialized_l00 = 1;
    }
    if (tip_menu_screen_third_initialized_l00 == 0) {
        gui_screen_init(tip_menu_screen_third_view, (void *)tip_menu_open, (void *)tip_menu_unload,
                      (void *)tip_menu_update, 0, 0);
        tip_menu_screen_third_initialized_l00 = 1;
    }
    if (tip_menu_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(tip_menu_screen_fourth_view, (void *)tip_menu_open, (void *)tip_menu_unload,
                      (void *)tip_menu_update, 0, 0);
        tip_menu_screen_fourth_initialized_l00 = 1;
    }
    copy = tip_menu_screen_table_level;
    return copy.f0[index];
}
