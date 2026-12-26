#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void quick_select_reset(void);
extern void quick_select_close(void);
extern void quick_select_update(void);

s32 quick_select_first_screen_initialized = 0;
s32 quick_select_second_screen_initialized = 0;
s32 quick_select_third_screen_initialized = 0;
s32 quick_select_fourth_screen_initialized = 0;
extern u8 quick_select_first_screen[];
extern u8 quick_select_second_screen[];
extern u8 quick_select_third_screen[];
extern u8 quick_select_fourth_screen[];
extern WordTable4 quick_select_screens;

// On first use register the four blocks `quick_select_first_screen`, `quick_select_second_screen`, `quick_select_third_screen` and
// `quick_select_fourth_screen` through `gui_screen_init` (with the callbacks `quick_select_reset`,
// `quick_select_close`, `quick_select_update`), each guarded by its own flag, then return word
// index of the table `quick_select_screens`.
s32 quick_select_screen_get(s32 index) {
    WordTable4 copy;
    if (quick_select_first_screen_initialized == 0) {
        gui_screen_init(quick_select_first_screen, (void *)quick_select_reset, (void *)quick_select_close,
                      (void *)quick_select_update, 0, 0);
        quick_select_first_screen_initialized = 1;
    }
    if (quick_select_second_screen_initialized == 0) {
        gui_screen_init(quick_select_second_screen, (void *)quick_select_reset, (void *)quick_select_close,
                      (void *)quick_select_update, 0, 0);
        quick_select_second_screen_initialized = 1;
    }
    if (quick_select_third_screen_initialized == 0) {
        gui_screen_init(quick_select_third_screen, (void *)quick_select_reset, (void *)quick_select_close,
                      (void *)quick_select_update, 0, 0);
        quick_select_third_screen_initialized = 1;
    }
    if (quick_select_fourth_screen_initialized == 0) {
        gui_screen_init(quick_select_fourth_screen, (void *)quick_select_reset, (void *)quick_select_close,
                      (void *)quick_select_update, 0, 0);
        quick_select_fourth_screen_initialized = 1;
    }
    copy = quick_select_screens;
    return copy.f0[index];
}
