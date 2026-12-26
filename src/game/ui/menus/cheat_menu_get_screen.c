#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void cheat_menu_screen_init(void);
extern void cheat_menu_unload(void);
extern void cheat_menu_update(void);

s32 cheat_menu_screen_first_initialized = 0;
s32 cheat_menu_screen_second_initialized = 0;
s32 cheat_menu_screen_third_initialized = 0;
s32 cheat_menu_screen_fourth_initialized = 0;
extern u8 cheat_menu_first_screen[];
extern u8 cheat_menu_second_screen[];
extern u8 cheat_menu_third_screen[];
extern u8 cheat_menu_fourth_screen[];
extern WordTable4 cheat_menu_screen_table;

// On first use register the four blocks `cheat_menu_first_screen`, `cheat_menu_second_screen`, `cheat_menu_third_screen` and
// `cheat_menu_fourth_screen` through `gui_screen_init` (with the callbacks `cheat_menu_screen_init`,
// `cheat_menu_unload`, `cheat_menu_update`), each guarded by its own flag, then return word
// index of the table `cheat_menu_screen_table`.
s32 cheat_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (cheat_menu_screen_first_initialized == 0) {
        gui_screen_init(cheat_menu_first_screen, (void *)cheat_menu_screen_init, (void *)cheat_menu_unload,
                      (void *)cheat_menu_update, 0, 0);
        cheat_menu_screen_first_initialized = 1;
    }
    if (cheat_menu_screen_second_initialized == 0) {
        gui_screen_init(cheat_menu_second_screen, (void *)cheat_menu_screen_init, (void *)cheat_menu_unload,
                      (void *)cheat_menu_update, 0, 0);
        cheat_menu_screen_second_initialized = 1;
    }
    if (cheat_menu_screen_third_initialized == 0) {
        gui_screen_init(cheat_menu_third_screen, (void *)cheat_menu_screen_init, (void *)cheat_menu_unload,
                      (void *)cheat_menu_update, 0, 0);
        cheat_menu_screen_third_initialized = 1;
    }
    if (cheat_menu_screen_fourth_initialized == 0) {
        gui_screen_init(cheat_menu_fourth_screen, (void *)cheat_menu_screen_init, (void *)cheat_menu_unload,
                      (void *)cheat_menu_update, 0, 0);
        cheat_menu_screen_fourth_initialized = 1;
    }
    copy = cheat_menu_screen_table;
    return copy.f0[index];
}
