#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void hud_health_reset(void);
extern void hud_health_close(void);
extern void hud_health_update(void);

s32 hud_health_first_screen_initialized = 0;
s32 hud_health_second_screen_initialized = 0;
s32 hud_health_third_screen_initialized = 0;
s32 hud_health_fourth_screen_initialized = 0;
extern u8 hud_health_first_screen[];
extern u8 hud_health_second_screen[];
extern u8 hud_health_third_screen[];
extern u8 hud_health_fourth_screen[];
extern WordTable4 hud_health_screens;

// On first use register the four blocks `hud_health_first_screen`, `hud_health_second_screen`, `hud_health_third_screen` and
// `hud_health_fourth_screen` through `gui_screen_init` (with the callbacks `hud_health_reset`,
// `hud_health_close`, `hud_health_update`), each guarded by its own flag, then return word
// index of the table `hud_health_screens`.
s32 hud_health_screen_get(s32 index) {
    WordTable4 copy;
    if (hud_health_first_screen_initialized == 0) {
        gui_screen_init(hud_health_first_screen, (void *)hud_health_reset, (void *)hud_health_close,
                      (void *)hud_health_update, 0, 0);
        hud_health_first_screen_initialized = 1;
    }
    if (hud_health_second_screen_initialized == 0) {
        gui_screen_init(hud_health_second_screen, (void *)hud_health_reset, (void *)hud_health_close,
                      (void *)hud_health_update, 0, 0);
        hud_health_second_screen_initialized = 1;
    }
    if (hud_health_third_screen_initialized == 0) {
        gui_screen_init(hud_health_third_screen, (void *)hud_health_reset, (void *)hud_health_close,
                      (void *)hud_health_update, 0, 0);
        hud_health_third_screen_initialized = 1;
    }
    if (hud_health_fourth_screen_initialized == 0) {
        gui_screen_init(hud_health_fourth_screen, (void *)hud_health_reset, (void *)hud_health_close,
                      (void *)hud_health_update, 0, 0);
        hud_health_fourth_screen_initialized = 1;
    }
    copy = hud_health_screens;
    return copy.f0[index];
}
