#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void ui_mode1_screen_enter(s32);
extern void ui_mode1_screen_exit(s32);

s32 ui_mode1_first_screen_ready = 0;
s32 ui_mode1_second_screen_ready = 0;
s32 ui_mode1_third_screen_ready = 0;
s32 ui_mode1_fourth_screen_ready = 0;
extern u8 ui_mode1_first_screen[];
extern u8 ui_mode1_second_screen[];
extern u8 ui_mode1_third_screen[];
extern u8 ui_mode1_fourth_screen[];
extern WordTable4 ui_mode1_screens;

/* Returns one of four per-context GUI screens, setting up each with its enter and exit handlers
   on first use. */
s32 ui_mode1_screen_get(s32 index) {
    WordTable4 copy;
    if (ui_mode1_first_screen_ready == 0) {
        gui_screen_init(ui_mode1_first_screen, (void *)ui_mode1_screen_enter, 0,
                      (void *)ui_mode1_screen_exit, 0, 0);
        ui_mode1_first_screen_ready = 1;
    }
    if (ui_mode1_second_screen_ready == 0) {
        gui_screen_init(ui_mode1_second_screen, (void *)ui_mode1_screen_enter, 0,
                      (void *)ui_mode1_screen_exit, 0, 0);
        ui_mode1_second_screen_ready = 1;
    }
    if (ui_mode1_third_screen_ready == 0) {
        gui_screen_init(ui_mode1_third_screen, (void *)ui_mode1_screen_enter, 0,
                      (void *)ui_mode1_screen_exit, 0, 0);
        ui_mode1_third_screen_ready = 1;
    }
    if (ui_mode1_fourth_screen_ready == 0) {
        gui_screen_init(ui_mode1_fourth_screen, (void *)ui_mode1_screen_enter, 0,
                      (void *)ui_mode1_screen_exit, 0, 0);
        ui_mode1_fourth_screen_ready = 1;
    }
    copy = ui_mode1_screens;
    return copy.f0[index];
}
