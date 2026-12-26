#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void star_map_enter(void);
extern void star_map_leave(void);
extern void star_map_update(void);

s32 star_map_first_screen_initialized = 0;
s32 star_map_second_screen_initialized = 0;
s32 star_map_third_screen_initialized = 0;
s32 star_map_fourth_screen_initialized = 0;
extern u8 star_map_first_screen[];
extern u8 star_map_second_screen[];
extern u8 star_map_third_screen[];
extern u8 star_map_fourth_screen[];
extern WordTable4 star_map_screens;

// On first use register the four blocks `star_map_first_screen`, `star_map_second_screen`, `star_map_third_screen` and
// `star_map_fourth_screen` through `gui_screen_init` (with the callbacks `star_map_enter`,
// `star_map_leave`, `star_map_update`), each guarded by its own flag, then return word
// index of the table `star_map_screens`.
s32 star_map_get_screen(s32 index) {
    WordTable4 copy;
    if (star_map_first_screen_initialized == 0) {
        gui_screen_init(star_map_first_screen, (void *)star_map_enter, (void *)star_map_leave,
                      (void *)star_map_update, 0, 0);
        star_map_first_screen_initialized = 1;
    }
    if (star_map_second_screen_initialized == 0) {
        gui_screen_init(star_map_second_screen, (void *)star_map_enter, (void *)star_map_leave,
                      (void *)star_map_update, 0, 0);
        star_map_second_screen_initialized = 1;
    }
    if (star_map_third_screen_initialized == 0) {
        gui_screen_init(star_map_third_screen, (void *)star_map_enter, (void *)star_map_leave,
                      (void *)star_map_update, 0, 0);
        star_map_third_screen_initialized = 1;
    }
    if (star_map_fourth_screen_initialized == 0) {
        gui_screen_init(star_map_fourth_screen, (void *)star_map_enter, (void *)star_map_leave,
                      (void *)star_map_update, 0, 0);
        star_map_fourth_screen_initialized = 1;
    }
    copy = star_map_screens;
    return copy.f0[index];
}
