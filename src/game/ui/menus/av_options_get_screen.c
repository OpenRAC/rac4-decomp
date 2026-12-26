#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void av_options_enter(void);
extern void av_options_leave(void);
extern void av_options_update(void);

s32 av_options_first_screen_initialized = 0;
s32 av_options_second_screen_initialized = 0;
s32 av_options_third_screen_initialized = 0;
s32 av_options_fourth_screen_initialized = 0;
extern u8 av_options_first_screen[];
extern u8 av_options_second_screen[];
extern u8 av_options_third_screen[];
extern u8 av_options_fourth_screen[];
extern WordTable4 av_options_screens;

// On first use register the four blocks `av_options_first_screen`, `av_options_second_screen`, `av_options_third_screen` and
// `av_options_fourth_screen` through `gui_screen_init` (with the callbacks `av_options_enter`,
// `av_options_leave`, `av_options_update`), each guarded by its own flag, then return word
// index of the table `av_options_screens`.
s32 av_options_get_screen(s32 index) {
    WordTable4 copy;
    if (av_options_first_screen_initialized == 0) {
        gui_screen_init(av_options_first_screen, (void *)av_options_enter, (void *)av_options_leave,
                      (void *)av_options_update, 0, 0);
        av_options_first_screen_initialized = 1;
    }
    if (av_options_second_screen_initialized == 0) {
        gui_screen_init(av_options_second_screen, (void *)av_options_enter, (void *)av_options_leave,
                      (void *)av_options_update, 0, 0);
        av_options_second_screen_initialized = 1;
    }
    if (av_options_third_screen_initialized == 0) {
        gui_screen_init(av_options_third_screen, (void *)av_options_enter, (void *)av_options_leave,
                      (void *)av_options_update, 0, 0);
        av_options_third_screen_initialized = 1;
    }
    if (av_options_fourth_screen_initialized == 0) {
        gui_screen_init(av_options_fourth_screen, (void *)av_options_enter, (void *)av_options_leave,
                      (void *)av_options_update, 0, 0);
        av_options_fourth_screen_initialized = 1;
    }
    copy = av_options_screens;
    return copy.f0[index];
}
