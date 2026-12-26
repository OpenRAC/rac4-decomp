#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void level_challenge_menu_open(void);
extern void level_challenge_menu_unload(void);
extern void level_challenge_menu_update(void);

s32 level_challenge_screen_first_initialized_l00 = 0;
s32 level_challenge_screen_second_initialized_l00 = 0;
s32 level_challenge_screen_third_initialized_l00 = 0;
s32 level_challenge_screen_fourth_initialized_l00 = 0;
extern u8 level_challenge_screen_first_view[];
extern u8 level_challenge_screen_second_view[];
extern u8 level_challenge_screen_third_view[];
extern u8 level_challenge_screen_fourth_view[];
extern WordTable4 level_challenge_screen_table_level;

// On first use register the four blocks `level_challenge_screen_first_view`, `level_challenge_screen_second_view`, `level_challenge_screen_third_view` and
// `level_challenge_screen_fourth_view` through `gui_screen_init` (with the callbacks `level_challenge_menu_open`,
// `level_challenge_menu_unload`, `level_challenge_menu_update`), each guarded by its own flag, then return word
// index of the table `level_challenge_screen_table_level`.
s32 level_challenge_screen_get_level(s32 index) {
    WordTable4 copy;
    if (level_challenge_screen_first_initialized_l00 == 0) {
        gui_screen_init(level_challenge_screen_first_view, (void *)level_challenge_menu_open, (void *)level_challenge_menu_unload,
                      (void *)level_challenge_menu_update, 0, 0);
        level_challenge_screen_first_initialized_l00 = 1;
    }
    if (level_challenge_screen_second_initialized_l00 == 0) {
        gui_screen_init(level_challenge_screen_second_view, (void *)level_challenge_menu_open, (void *)level_challenge_menu_unload,
                      (void *)level_challenge_menu_update, 0, 0);
        level_challenge_screen_second_initialized_l00 = 1;
    }
    if (level_challenge_screen_third_initialized_l00 == 0) {
        gui_screen_init(level_challenge_screen_third_view, (void *)level_challenge_menu_open, (void *)level_challenge_menu_unload,
                      (void *)level_challenge_menu_update, 0, 0);
        level_challenge_screen_third_initialized_l00 = 1;
    }
    if (level_challenge_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(level_challenge_screen_fourth_view, (void *)level_challenge_menu_open, (void *)level_challenge_menu_unload,
                      (void *)level_challenge_menu_update, 0, 0);
        level_challenge_screen_fourth_initialized_l00 = 1;
    }
    copy = level_challenge_screen_table_level;
    return copy.f0[index];
}
