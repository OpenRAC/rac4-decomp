#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void weapon_mod_menu_init(void);
extern void weapon_mod_menu_shutdown(void);
extern void weapon_mod_menu_update(void);

s32 weapon_mod_menu_screen_first_initialized_l00 = 0;
s32 weapon_mod_menu_screen_second_initialized_l00 = 0;
s32 weapon_mod_menu_screen_third_initialized_l00 = 0;
s32 weapon_mod_menu_screen_fourth_initialized_l00 = 0;
extern u8 weapon_mod_menu_screen_first_view[];
extern u8 weapon_mod_menu_screen_second_view[];
extern u8 weapon_mod_menu_screen_third_view[];
extern u8 weapon_mod_menu_screen_fourth_view[];
extern WordTable4 weapon_mod_menu_screen_table_level;

// On first use register the four blocks `weapon_mod_menu_screen_first_view`, `weapon_mod_menu_screen_second_view`, `weapon_mod_menu_screen_third_view` and
// `weapon_mod_menu_screen_fourth_view` through `gui_screen_init` (with the callbacks `weapon_mod_menu_init`,
// `weapon_mod_menu_shutdown`, `weapon_mod_menu_update`), each guarded by its own flag, then return word
// index of the table `weapon_mod_menu_screen_table_level`.
s32 weapon_mod_menu_get_screen_level(s32 index) {
    WordTable4 copy;
    if (weapon_mod_menu_screen_first_initialized_l00 == 0) {
        gui_screen_init(weapon_mod_menu_screen_first_view, (void *)weapon_mod_menu_init, (void *)weapon_mod_menu_shutdown,
                      (void *)weapon_mod_menu_update, 0, 0);
        weapon_mod_menu_screen_first_initialized_l00 = 1;
    }
    if (weapon_mod_menu_screen_second_initialized_l00 == 0) {
        gui_screen_init(weapon_mod_menu_screen_second_view, (void *)weapon_mod_menu_init, (void *)weapon_mod_menu_shutdown,
                      (void *)weapon_mod_menu_update, 0, 0);
        weapon_mod_menu_screen_second_initialized_l00 = 1;
    }
    if (weapon_mod_menu_screen_third_initialized_l00 == 0) {
        gui_screen_init(weapon_mod_menu_screen_third_view, (void *)weapon_mod_menu_init, (void *)weapon_mod_menu_shutdown,
                      (void *)weapon_mod_menu_update, 0, 0);
        weapon_mod_menu_screen_third_initialized_l00 = 1;
    }
    if (weapon_mod_menu_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(weapon_mod_menu_screen_fourth_view, (void *)weapon_mod_menu_init, (void *)weapon_mod_menu_shutdown,
                      (void *)weapon_mod_menu_update, 0, 0);
        weapon_mod_menu_screen_fourth_initialized_l00 = 1;
    }
    copy = weapon_mod_menu_screen_table_level;
    return copy.f0[index];
}
