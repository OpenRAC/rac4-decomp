#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void weapon_mod_menu_init(void);
extern void weapon_mod_menu_shutdown(void);
extern void weapon_mod_menu_update(void);
extern void func_004C1FA0(void);

s32 weapon_mod_menu_first_screen_initialized = 0;
s32 weapon_mod_menu_second_screen_initialized = 0;
s32 weapon_mod_menu_third_screen_initialized = 0;
s32 weapon_mod_menu_fourth_screen_initialized = 0;
extern u8 weapon_mod_menu_first_screen[];
extern u8 weapon_mod_menu_second_screen[];
extern u8 weapon_mod_menu_third_screen[];
extern u8 weapon_mod_menu_fourth_screen[];
extern WordTable4 weapon_mod_menu_screens;

// On first use register the four blocks `weapon_mod_menu_first_screen`, `weapon_mod_menu_second_screen`, `weapon_mod_menu_third_screen` and
// `weapon_mod_menu_fourth_screen` through `gui_screen_init` (with the callbacks `weapon_mod_menu_init`,
// `weapon_mod_menu_shutdown`, func_004C1FA0; the last callback is entered 8 bytes past its
// symbol), each guarded by its own flag, then return word index of the table
// `weapon_mod_menu_screens`.
s32 weapon_mod_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (weapon_mod_menu_first_screen_initialized == 0) {
        gui_screen_init(weapon_mod_menu_first_screen, (void *)weapon_mod_menu_init, (void *)weapon_mod_menu_shutdown,
                      (void *)((u8 *)weapon_mod_menu_update), 0, 0);
        weapon_mod_menu_first_screen_initialized = 1;
    }
    if (weapon_mod_menu_second_screen_initialized == 0) {
        gui_screen_init(weapon_mod_menu_second_screen, (void *)weapon_mod_menu_init, (void *)weapon_mod_menu_shutdown,
                      (void *)((u8 *)weapon_mod_menu_update), 0, 0);
        weapon_mod_menu_second_screen_initialized = 1;
    }
    if (weapon_mod_menu_third_screen_initialized == 0) {
        gui_screen_init(weapon_mod_menu_third_screen, (void *)weapon_mod_menu_init, (void *)weapon_mod_menu_shutdown,
                      (void *)((u8 *)weapon_mod_menu_update), 0, 0);
        weapon_mod_menu_third_screen_initialized = 1;
    }
    if (weapon_mod_menu_fourth_screen_initialized == 0) {
        gui_screen_init(weapon_mod_menu_fourth_screen, (void *)weapon_mod_menu_init, (void *)weapon_mod_menu_shutdown,
                      (void *)((u8 *)weapon_mod_menu_update), 0, 0);
        weapon_mod_menu_fourth_screen_initialized = 1;
    }
    copy = weapon_mod_menu_screens;
    return copy.f0[index];
}
