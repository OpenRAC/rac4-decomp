#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void controls_page_enter(void);
extern void controls_page_leave(void);
extern void controls_page_update(void);

s32 controls_page_first_screen_initialized = 0;
s32 controls_page_second_screen_initialized = 0;
s32 controls_page_third_screen_initialized = 0;
s32 controls_page_fourth_screen_initialized = 0;
extern u8 controls_page_first_screen[];
extern u8 controls_page_second_screen[];
extern u8 controls_page_third_screen[];
extern u8 controls_page_fourth_screen[];
extern WordTable4 controls_page_screens;

// On first use register the four blocks `controls_page_first_screen`, `controls_page_second_screen`, `controls_page_third_screen` and
// `controls_page_fourth_screen` through `gui_screen_init` (with the callbacks `controls_page_enter`,
// `controls_page_leave`, `controls_page_update`), each guarded by its own flag, then return word
// index of the table `controls_page_screens`.
s32 controls_page_get_screen(s32 index) {
    WordTable4 copy;
    if (controls_page_first_screen_initialized == 0) {
        gui_screen_init(controls_page_first_screen, (void *)controls_page_enter, (void *)controls_page_leave,
                      (void *)controls_page_update, 0, 0);
        controls_page_first_screen_initialized = 1;
    }
    if (controls_page_second_screen_initialized == 0) {
        gui_screen_init(controls_page_second_screen, (void *)controls_page_enter, (void *)controls_page_leave,
                      (void *)controls_page_update, 0, 0);
        controls_page_second_screen_initialized = 1;
    }
    if (controls_page_third_screen_initialized == 0) {
        gui_screen_init(controls_page_third_screen, (void *)controls_page_enter, (void *)controls_page_leave,
                      (void *)controls_page_update, 0, 0);
        controls_page_third_screen_initialized = 1;
    }
    if (controls_page_fourth_screen_initialized == 0) {
        gui_screen_init(controls_page_fourth_screen, (void *)controls_page_enter, (void *)controls_page_leave,
                      (void *)controls_page_update, 0, 0);
        controls_page_fourth_screen_initialized = 1;
    }
    copy = controls_page_screens;
    return copy.f0[index];
}
