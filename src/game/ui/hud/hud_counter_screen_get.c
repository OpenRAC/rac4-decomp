#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void hud_counter_reset(void);
extern void hud_counter_close(void);
extern void hud_counter_update(void);

s32 hud_counter_first_screen_initialized = 0;
s32 hud_counter_second_screen_initialized = 0;
s32 hud_counter_third_screen_initialized = 0;
s32 hud_counter_fourth_screen_initialized = 0;
extern u8 hud_counter_first_screen[];
extern u8 hud_counter_second_screen[];
extern u8 hud_counter_third_screen[];
extern u8 hud_counter_fourth_screen[];
extern WordTable4 hud_counter_screens;

// On first use register the four blocks `hud_counter_first_screen`, `hud_counter_second_screen`, `hud_counter_third_screen` and
// `hud_counter_fourth_screen` through `gui_screen_init` (with the callbacks `hud_counter_reset`,
// `hud_counter_close`, `hud_counter_update`), each guarded by its own flag, then return word
// index of the table `hud_counter_screens`.
s32 hud_counter_screen_get(s32 index) {
    WordTable4 copy;
    if (hud_counter_first_screen_initialized == 0) {
        gui_screen_init(hud_counter_first_screen, (void *)hud_counter_reset, (void *)hud_counter_close,
                      (void *)hud_counter_update, 0, 0);
        hud_counter_first_screen_initialized = 1;
    }
    if (hud_counter_second_screen_initialized == 0) {
        gui_screen_init(hud_counter_second_screen, (void *)hud_counter_reset, (void *)hud_counter_close,
                      (void *)hud_counter_update, 0, 0);
        hud_counter_second_screen_initialized = 1;
    }
    if (hud_counter_third_screen_initialized == 0) {
        gui_screen_init(hud_counter_third_screen, (void *)hud_counter_reset, (void *)hud_counter_close,
                      (void *)hud_counter_update, 0, 0);
        hud_counter_third_screen_initialized = 1;
    }
    if (hud_counter_fourth_screen_initialized == 0) {
        gui_screen_init(hud_counter_fourth_screen, (void *)hud_counter_reset, (void *)hud_counter_close,
                      (void *)hud_counter_update, 0, 0);
        hud_counter_fourth_screen_initialized = 1;
    }
    copy = hud_counter_screens;
    return copy.f0[index];
}
