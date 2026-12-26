#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void hud_counter_reset(void);
extern void hud_counter_close(void);
extern void hud_counter_update(void);

s32 hud_counter_first_screen_level_initialized = 0;
s32 hud_counter_second_screen_level_initialized = 0;
s32 hud_counter_third_screen_level_initialized = 0;
s32 hud_counter_fourth_screen_level_initialized = 0;
extern u8 hud_counter_screen_player_one[];
extern u8 hud_counter_screen_player_two[];
extern u8 hud_counter_screen_player_three[];
extern u8 hud_counter_screen_player_four[];
extern WordTable4 hud_counter_screen_table_level;

// On first use register the four blocks `hud_counter_screen_player_one`, `hud_counter_screen_player_two`, `hud_counter_screen_player_three` and
// `hud_counter_screen_player_four` through `gui_screen_init` (with the callbacks `hud_counter_reset`,
// `hud_counter_close`, `hud_counter_update`), each guarded by its own flag, then return word
// index of the table `hud_counter_screen_table_level`.
s32 hud_counter_screen_get_level(s32 index) {
    WordTable4 copy;
    if (hud_counter_first_screen_level_initialized == 0) {
        gui_screen_init(hud_counter_screen_player_one, (void *)hud_counter_reset, (void *)hud_counter_close,
                      (void *)hud_counter_update, 0, 0);
        hud_counter_first_screen_level_initialized = 1;
    }
    if (hud_counter_second_screen_level_initialized == 0) {
        gui_screen_init(hud_counter_screen_player_two, (void *)hud_counter_reset, (void *)hud_counter_close,
                      (void *)hud_counter_update, 0, 0);
        hud_counter_second_screen_level_initialized = 1;
    }
    if (hud_counter_third_screen_level_initialized == 0) {
        gui_screen_init(hud_counter_screen_player_three, (void *)hud_counter_reset, (void *)hud_counter_close,
                      (void *)hud_counter_update, 0, 0);
        hud_counter_third_screen_level_initialized = 1;
    }
    if (hud_counter_fourth_screen_level_initialized == 0) {
        gui_screen_init(hud_counter_screen_player_four, (void *)hud_counter_reset, (void *)hud_counter_close,
                      (void *)hud_counter_update, 0, 0);
        hud_counter_fourth_screen_level_initialized = 1;
    }
    copy = hud_counter_screen_table_level;
    return copy.f0[index];
}
