#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void dpad_hud_create(void);
extern void dpad_hud_screen_exit(void);
extern void dpad_hud_update(void);

s32 dpad_hud_first_screen_level_initialized = 0;
s32 dpad_hud_second_screen_level_initialized = 0;
s32 dpad_hud_third_screen_level_initialized = 0;
s32 dpad_hud_fourth_screen_level_initialized = 0;
extern u8 dpad_hud_screen_player_one[];
extern u8 dpad_hud_screen_player_two[];
extern u8 dpad_hud_screen_player_three[];
extern u8 dpad_hud_screen_player_four[];
extern WordTable4 dpad_hud_screen_table_level;

// On first use register the four blocks `dpad_hud_screen_player_one`, `dpad_hud_screen_player_two`, `dpad_hud_screen_player_three` and
// `dpad_hud_screen_player_four` through `gui_screen_init` (with the callbacks `dpad_hud_create`,
// `dpad_hud_screen_exit`, `dpad_hud_update`), each guarded by its own flag, then return word
// index of the table `dpad_hud_screen_table_level`.
s32 dpad_hud_screen_get_level(s32 index) {
    WordTable4 copy;
    if (dpad_hud_first_screen_level_initialized == 0) {
        gui_screen_init(dpad_hud_screen_player_one, (void *)dpad_hud_create, (void *)dpad_hud_screen_exit,
                      (void *)dpad_hud_update, 0, 0);
        dpad_hud_first_screen_level_initialized = 1;
    }
    if (dpad_hud_second_screen_level_initialized == 0) {
        gui_screen_init(dpad_hud_screen_player_two, (void *)dpad_hud_create, (void *)dpad_hud_screen_exit,
                      (void *)dpad_hud_update, 0, 0);
        dpad_hud_second_screen_level_initialized = 1;
    }
    if (dpad_hud_third_screen_level_initialized == 0) {
        gui_screen_init(dpad_hud_screen_player_three, (void *)dpad_hud_create, (void *)dpad_hud_screen_exit,
                      (void *)dpad_hud_update, 0, 0);
        dpad_hud_third_screen_level_initialized = 1;
    }
    if (dpad_hud_fourth_screen_level_initialized == 0) {
        gui_screen_init(dpad_hud_screen_player_four, (void *)dpad_hud_create, (void *)dpad_hud_screen_exit,
                      (void *)dpad_hud_update, 0, 0);
        dpad_hud_fourth_screen_level_initialized = 1;
    }
    copy = dpad_hud_screen_table_level;
    return copy.f0[index];
}
