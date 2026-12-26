#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void controls_page_enter(void);
extern void controls_page_leave(void);
extern void controls_page_update(void);

s32 controls_page_first_screen_level_initialized = 0;
s32 controls_page_second_screen_level_initialized = 0;
s32 controls_page_third_screen_level_initialized = 0;
s32 controls_page_fourth_screen_level_initialized = 0;
extern u8 controls_page_screen_first_view[];
extern u8 controls_page_screen_second_view[];
extern u8 controls_page_screen_third_view[];
extern u8 controls_page_screen_fourth_view[];
extern WordTable4 controls_page_screen_table_level;

// On first use register the four blocks `controls_page_screen_first_view`, `controls_page_screen_second_view`, `controls_page_screen_third_view` and
// `controls_page_screen_fourth_view` through `gui_screen_init` (with the callbacks `controls_page_enter`,
// `controls_page_leave`, `controls_page_update`), each guarded by its own flag, then return word
// index of the table `controls_page_screen_table_level`.
s32 controls_page_screen_get_level(s32 index) {
    WordTable4 copy;
    if (controls_page_first_screen_level_initialized == 0) {
        gui_screen_init(controls_page_screen_first_view, (void *)controls_page_enter, (void *)controls_page_leave,
                      (void *)controls_page_update, 0, 0);
        controls_page_first_screen_level_initialized = 1;
    }
    if (controls_page_second_screen_level_initialized == 0) {
        gui_screen_init(controls_page_screen_second_view, (void *)controls_page_enter, (void *)controls_page_leave,
                      (void *)controls_page_update, 0, 0);
        controls_page_second_screen_level_initialized = 1;
    }
    if (controls_page_third_screen_level_initialized == 0) {
        gui_screen_init(controls_page_screen_third_view, (void *)controls_page_enter, (void *)controls_page_leave,
                      (void *)controls_page_update, 0, 0);
        controls_page_third_screen_level_initialized = 1;
    }
    if (controls_page_fourth_screen_level_initialized == 0) {
        gui_screen_init(controls_page_screen_fourth_view, (void *)controls_page_enter, (void *)controls_page_leave,
                      (void *)controls_page_update, 0, 0);
        controls_page_fourth_screen_level_initialized = 1;
    }
    copy = controls_page_screen_table_level;
    return copy.f0[index];
}
