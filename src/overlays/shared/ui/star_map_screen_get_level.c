#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void star_map_enter(void);
extern void star_map_leave(void);
extern void star_map_update(void);

s32 star_map_screen_first_initialized_l00 = 0;
s32 star_map_screen_second_initialized_l00 = 0;
s32 star_map_screen_third_initialized_l00 = 0;
s32 star_map_screen_fourth_initialized_l00 = 0;
extern u8 star_map_screen_first_view[];
extern u8 star_map_screen_second_view[];
extern u8 star_map_screen_third_view[];
extern u8 star_map_screen_fourth_view[];
extern WordTable4 star_map_screen_table_level;

// On first use register the four blocks `star_map_screen_first_view`, `star_map_screen_second_view`, `star_map_screen_third_view` and
// `star_map_screen_fourth_view` through `gui_screen_init` (with the callbacks `star_map_enter`,
// `star_map_leave`, `star_map_update`), each guarded by its own flag, then return word
// index of the table `star_map_screen_table_level`.
s32 star_map_screen_get_level(s32 index) {
    WordTable4 copy;
    if (star_map_screen_first_initialized_l00 == 0) {
        gui_screen_init(star_map_screen_first_view, (void *)star_map_enter, (void *)star_map_leave,
                      (void *)star_map_update, 0, 0);
        star_map_screen_first_initialized_l00 = 1;
    }
    if (star_map_screen_second_initialized_l00 == 0) {
        gui_screen_init(star_map_screen_second_view, (void *)star_map_enter, (void *)star_map_leave,
                      (void *)star_map_update, 0, 0);
        star_map_screen_second_initialized_l00 = 1;
    }
    if (star_map_screen_third_initialized_l00 == 0) {
        gui_screen_init(star_map_screen_third_view, (void *)star_map_enter, (void *)star_map_leave,
                      (void *)star_map_update, 0, 0);
        star_map_screen_third_initialized_l00 = 1;
    }
    if (star_map_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(star_map_screen_fourth_view, (void *)star_map_enter, (void *)star_map_leave,
                      (void *)star_map_update, 0, 0);
        star_map_screen_fourth_initialized_l00 = 1;
    }
    copy = star_map_screen_table_level;
    return copy.f0[index];
}
