#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void map_view_reset(void);
extern void map_close(void);
extern void map_overlay_update(void);

s32 map_first_screen_initialized = 0;
s32 map_second_screen_initialized = 0;
s32 map_third_screen_initialized = 0;
s32 map_fourth_screen_initialized = 0;
extern u8 map_first_screen[];
extern u8 map_second_screen[];
extern u8 map_third_screen[];
extern u8 map_fourth_screen[];
extern WordTable4 map_screens;

// On first use register the four blocks `map_first_screen`, `map_second_screen`, `map_third_screen` and
// `map_fourth_screen` through `gui_screen_init` (with the callbacks `map_view_reset`,
// `map_close`, `map_overlay_update`), each guarded by its own flag, then return word
// index of the table `map_screens`.
s32 map_screen_get(s32 index) {
    WordTable4 copy;
    if (map_first_screen_initialized == 0) {
        gui_screen_init(map_first_screen, (void *)map_view_reset, (void *)map_close,
                      (void *)map_overlay_update, 0, 0);
        map_first_screen_initialized = 1;
    }
    if (map_second_screen_initialized == 0) {
        gui_screen_init(map_second_screen, (void *)map_view_reset, (void *)map_close,
                      (void *)map_overlay_update, 0, 0);
        map_second_screen_initialized = 1;
    }
    if (map_third_screen_initialized == 0) {
        gui_screen_init(map_third_screen, (void *)map_view_reset, (void *)map_close,
                      (void *)map_overlay_update, 0, 0);
        map_third_screen_initialized = 1;
    }
    if (map_fourth_screen_initialized == 0) {
        gui_screen_init(map_fourth_screen, (void *)map_view_reset, (void *)map_close,
                      (void *)map_overlay_update, 0, 0);
        map_fourth_screen_initialized = 1;
    }
    copy = map_screens;
    return copy.f0[index];
}
