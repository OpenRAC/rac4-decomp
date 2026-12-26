#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void quick_select_reset(void);
extern void quick_select_close(void);
extern void quick_select_update(void);

s32 quick_select_first_screen_level_initialized = 0;
s32 quick_select_second_screen_level_initialized = 0;
s32 quick_select_third_screen_level_initialized = 0;
s32 quick_select_fourth_screen_level_initialized = 0;
extern u8 quick_select_screen_player_one[];
extern u8 quick_select_screen_player_two[];
extern u8 quick_select_screen_player_three[];
extern u8 quick_select_screen_player_four[];
extern WordTable4 quick_select_screen_table_level;

// On first use register the four blocks `quick_select_screen_player_one`, `quick_select_screen_player_two`, `quick_select_screen_player_three` and
// `quick_select_screen_player_four` through `gui_screen_init` (with the callbacks `quick_select_reset`,
// `quick_select_close`, `quick_select_update`), each guarded by its own flag, then return word
// index of the table `quick_select_screen_table_level`.
s32 quick_select_screen_get_level(s32 index) {
    WordTable4 copy;
    if (quick_select_first_screen_level_initialized == 0) {
        gui_screen_init(quick_select_screen_player_one, (void *)quick_select_reset, (void *)quick_select_close,
                      (void *)quick_select_update, 0, 0);
        quick_select_first_screen_level_initialized = 1;
    }
    if (quick_select_second_screen_level_initialized == 0) {
        gui_screen_init(quick_select_screen_player_two, (void *)quick_select_reset, (void *)quick_select_close,
                      (void *)quick_select_update, 0, 0);
        quick_select_second_screen_level_initialized = 1;
    }
    if (quick_select_third_screen_level_initialized == 0) {
        gui_screen_init(quick_select_screen_player_three, (void *)quick_select_reset, (void *)quick_select_close,
                      (void *)quick_select_update, 0, 0);
        quick_select_third_screen_level_initialized = 1;
    }
    if (quick_select_fourth_screen_level_initialized == 0) {
        gui_screen_init(quick_select_screen_player_four, (void *)quick_select_reset, (void *)quick_select_close,
                      (void *)quick_select_update, 0, 0);
        quick_select_fourth_screen_level_initialized = 1;
    }
    copy = quick_select_screen_table_level;
    return copy.f0[index];
}
