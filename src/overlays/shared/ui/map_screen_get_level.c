#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void map_view_reset(void);
extern void map_close(void);
extern void map_overlay_update(void);

s32 map_first_screen_level_initialized = 0;
s32 map_second_screen_level_initialized = 0;
s32 map_third_screen_level_initialized = 0;
s32 map_fourth_screen_level_initialized = 0;
extern u8 map_screen_player_one[];
extern u8 map_screen_player_two[];
extern u8 map_screen_player_three[];
extern u8 map_screen_player_four[];
extern WordTable4 map_screen_table_level;

// On first use register the four blocks `map_screen_player_one`, `map_screen_player_two`, `map_screen_player_three` and
// `map_screen_player_four` through `gui_screen_init` (with the callbacks `map_view_reset`,
// `map_close`, `map_overlay_update`), each guarded by its own flag, then return word
// index of the table `map_screen_table_level`.
s32 map_screen_get_level(s32 index) {
    WordTable4 copy;
    if (map_first_screen_level_initialized == 0) {
        gui_screen_init(map_screen_player_one, (void *)map_view_reset, (void *)map_close,
                      (void *)map_overlay_update, 0, 0);
        map_first_screen_level_initialized = 1;
    }
    if (map_second_screen_level_initialized == 0) {
        gui_screen_init(map_screen_player_two, (void *)map_view_reset, (void *)map_close,
                      (void *)map_overlay_update, 0, 0);
        map_second_screen_level_initialized = 1;
    }
    if (map_third_screen_level_initialized == 0) {
        gui_screen_init(map_screen_player_three, (void *)map_view_reset, (void *)map_close,
                      (void *)map_overlay_update, 0, 0);
        map_third_screen_level_initialized = 1;
    }
    if (map_fourth_screen_level_initialized == 0) {
        gui_screen_init(map_screen_player_four, (void *)map_view_reset, (void *)map_close,
                      (void *)map_overlay_update, 0, 0);
        map_fourth_screen_level_initialized = 1;
    }
    copy = map_screen_table_level;
    return copy.f0[index];
}
