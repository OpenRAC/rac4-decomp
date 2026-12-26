#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void cheat_menu_screen_init(void);
extern void cheat_menu_unload(void);
extern void cheat_menu_update(void);

s32 cheat_menu_screen_first_initialized_l00 = 0;
s32 cheat_menu_screen_second_initialized_l00 = 0;
s32 cheat_menu_screen_third_initialized_l00 = 0;
s32 cheat_menu_screen_fourth_initialized_l00 = 0;
extern u8 cheat_menu_screen_first_view[];
extern u8 cheat_menu_screen_second_view[];
extern u8 cheat_menu_screen_third_view[];
extern u8 cheat_menu_screen_fourth_view[];
extern WordTable4 cheat_menu_screen_table_level;

// On first use register the four blocks `cheat_menu_screen_first_view`, `cheat_menu_screen_second_view`, `cheat_menu_screen_third_view` and
// `cheat_menu_screen_fourth_view` through `gui_screen_init` (with the callbacks `cheat_menu_screen_init`,
// `cheat_menu_unload`, `cheat_menu_update`), each guarded by its own flag, then return word
// index of the table `cheat_menu_screen_table_level`.
s32 cheat_menu_screen_get_level(s32 index) {
    WordTable4 copy;
    if (cheat_menu_screen_first_initialized_l00 == 0) {
        gui_screen_init(cheat_menu_screen_first_view, (void *)cheat_menu_screen_init, (void *)cheat_menu_unload,
                      (void *)cheat_menu_update, 0, 0);
        cheat_menu_screen_first_initialized_l00 = 1;
    }
    if (cheat_menu_screen_second_initialized_l00 == 0) {
        gui_screen_init(cheat_menu_screen_second_view, (void *)cheat_menu_screen_init, (void *)cheat_menu_unload,
                      (void *)cheat_menu_update, 0, 0);
        cheat_menu_screen_second_initialized_l00 = 1;
    }
    if (cheat_menu_screen_third_initialized_l00 == 0) {
        gui_screen_init(cheat_menu_screen_third_view, (void *)cheat_menu_screen_init, (void *)cheat_menu_unload,
                      (void *)cheat_menu_update, 0, 0);
        cheat_menu_screen_third_initialized_l00 = 1;
    }
    if (cheat_menu_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(cheat_menu_screen_fourth_view, (void *)cheat_menu_screen_init, (void *)cheat_menu_unload,
                      (void *)cheat_menu_update, 0, 0);
        cheat_menu_screen_fourth_initialized_l00 = 1;
    }
    copy = cheat_menu_screen_table_level;
    return copy.f0[index];
}
