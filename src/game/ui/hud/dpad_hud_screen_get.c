#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void dpad_hud_create(void);
extern void dpad_hud_screen_exit(void);
extern void dpad_hud_update(void);

s32 dpad_hud_first_screen_initialized = 0;
s32 dpad_hud_second_screen_initialized = 0;
s32 dpad_hud_third_screen_initialized = 0;
s32 dpad_hud_fourth_screen_initialized = 0;
extern u8 dpad_hud_first_screen[];
extern u8 dpad_hud_second_screen[];
extern u8 dpad_hud_third_screen[];
extern u8 dpad_hud_fourth_screen[];
extern WordTable4 dpad_hud_screens;

// On first use register the four blocks `dpad_hud_first_screen`, `dpad_hud_second_screen`, `dpad_hud_third_screen` and
// `dpad_hud_fourth_screen` through `gui_screen_init` (with the callbacks `dpad_hud_create`,
// `dpad_hud_screen_exit`, `dpad_hud_update`), each guarded by its own flag, then return word
// index of the table `dpad_hud_screens`.
s32 dpad_hud_screen_get(s32 index) {
    WordTable4 copy;
    if (dpad_hud_first_screen_initialized == 0) {
        gui_screen_init(dpad_hud_first_screen, (void *)dpad_hud_create, (void *)dpad_hud_screen_exit,
                      (void *)dpad_hud_update, 0, 0);
        dpad_hud_first_screen_initialized = 1;
    }
    if (dpad_hud_second_screen_initialized == 0) {
        gui_screen_init(dpad_hud_second_screen, (void *)dpad_hud_create, (void *)dpad_hud_screen_exit,
                      (void *)dpad_hud_update, 0, 0);
        dpad_hud_second_screen_initialized = 1;
    }
    if (dpad_hud_third_screen_initialized == 0) {
        gui_screen_init(dpad_hud_third_screen, (void *)dpad_hud_create, (void *)dpad_hud_screen_exit,
                      (void *)dpad_hud_update, 0, 0);
        dpad_hud_third_screen_initialized = 1;
    }
    if (dpad_hud_fourth_screen_initialized == 0) {
        gui_screen_init(dpad_hud_fourth_screen, (void *)dpad_hud_create, (void *)dpad_hud_screen_exit,
                      (void *)dpad_hud_update, 0, 0);
        dpad_hud_fourth_screen_initialized = 1;
    }
    copy = dpad_hud_screens;
    return copy.f0[index];
}
