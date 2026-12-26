#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void level_challenge_menu_open(void);
extern void level_challenge_menu_unload(void);
extern void level_challenge_menu_update(void);

s32 level_challenge_menu_screen_initialized = 0;
s32 level_challenge_menu_screen_second_initialized = 0;
s32 level_challenge_menu_screen_third_initialized = 0;
s32 level_challenge_menu_screen_fourth_initialized = 0;
extern u8 level_challenge_menu_first_screen[];
extern u8 level_challenge_menu_second_screen[];
extern u8 level_challenge_menu_third_screen[];
extern u8 level_challenge_menu_fourth_screen[];
extern WordTable4 level_challenge_menu_screen_table;

// On first use register the four blocks `level_challenge_menu_first_screen`, `level_challenge_menu_second_screen`, `level_challenge_menu_third_screen` and
// `level_challenge_menu_fourth_screen` through `gui_screen_init` (with the callbacks `level_challenge_menu_open`,
// `level_challenge_menu_unload`, `level_challenge_menu_update`), each guarded by its own flag, then return word
// index of the table `level_challenge_menu_screen_table`.
s32 level_challenge_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (level_challenge_menu_screen_initialized == 0) {
        gui_screen_init(level_challenge_menu_first_screen, (void *)level_challenge_menu_open, (void *)level_challenge_menu_unload,
                      (void *)level_challenge_menu_update, 0, 0);
        level_challenge_menu_screen_initialized = 1;
    }
    if (level_challenge_menu_screen_second_initialized == 0) {
        gui_screen_init(level_challenge_menu_second_screen, (void *)level_challenge_menu_open, (void *)level_challenge_menu_unload,
                      (void *)level_challenge_menu_update, 0, 0);
        level_challenge_menu_screen_second_initialized = 1;
    }
    if (level_challenge_menu_screen_third_initialized == 0) {
        gui_screen_init(level_challenge_menu_third_screen, (void *)level_challenge_menu_open, (void *)level_challenge_menu_unload,
                      (void *)level_challenge_menu_update, 0, 0);
        level_challenge_menu_screen_third_initialized = 1;
    }
    if (level_challenge_menu_screen_fourth_initialized == 0) {
        gui_screen_init(level_challenge_menu_fourth_screen, (void *)level_challenge_menu_open, (void *)level_challenge_menu_unload,
                      (void *)level_challenge_menu_update, 0, 0);
        level_challenge_menu_screen_fourth_initialized = 1;
    }
    copy = level_challenge_menu_screen_table;
    return copy.f0[index];
}
