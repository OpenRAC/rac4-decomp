#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void av_options_enter(void);
extern void av_options_leave(void);
extern void av_options_update(void);

s32 av_options_first_screen_level_initialized = 0;
s32 av_options_second_screen_level_initialized = 0;
s32 av_options_screen_third_initialized_l00 = 0;
s32 av_options_screen_fourth_initialized_l00 = 0;
extern u8 av_options_screen_first_view[];
extern u8 av_options_screen_second_view[];
extern u8 av_options_screen_third_view[];
extern u8 av_options_screen_fourth_view[];
extern WordTable4 av_options_screen_table_level;

// On first use register the four blocks `av_options_screen_first_view`, `av_options_screen_second_view`, `av_options_screen_third_view` and
// `av_options_screen_fourth_view` through `gui_screen_init` (with the callbacks `av_options_enter`,
// `av_options_leave`, `av_options_update`), each guarded by its own flag, then return word
// index of the table `av_options_screen_table_level`.
s32 av_options_screen_get_level(s32 index) {
    WordTable4 copy;
    if (av_options_first_screen_level_initialized == 0) {
        gui_screen_init(av_options_screen_first_view, (void *)av_options_enter, (void *)av_options_leave,
                      (void *)av_options_update, 0, 0);
        av_options_first_screen_level_initialized = 1;
    }
    if (av_options_second_screen_level_initialized == 0) {
        gui_screen_init(av_options_screen_second_view, (void *)av_options_enter, (void *)av_options_leave,
                      (void *)av_options_update, 0, 0);
        av_options_second_screen_level_initialized = 1;
    }
    if (av_options_screen_third_initialized_l00 == 0) {
        gui_screen_init(av_options_screen_third_view, (void *)av_options_enter, (void *)av_options_leave,
                      (void *)av_options_update, 0, 0);
        av_options_screen_third_initialized_l00 = 1;
    }
    if (av_options_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(av_options_screen_fourth_view, (void *)av_options_enter, (void *)av_options_leave,
                      (void *)av_options_update, 0, 0);
        av_options_screen_fourth_initialized_l00 = 1;
    }
    copy = av_options_screen_table_level;
    return copy.f0[index];
}
