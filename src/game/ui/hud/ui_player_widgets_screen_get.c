#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void ui_player_widgets_create_forward(void);
extern void ui_widgets_destroy_forward(void);
extern void ui_player_widgets_update(void);

s32 ui_player_widgets_first_screen_initialized = 0;
s32 ui_player_widgets_second_screen_initialized = 0;
s32 ui_player_widgets_third_screen_initialized = 0;
s32 ui_player_widgets_fourth_screen_initialized = 0;
extern u8 ui_player_widgets_first_screen[];
extern u8 ui_player_widgets_second_screen[];
extern u8 ui_player_widgets_third_screen[];
extern u8 ui_player_widgets_fourth_screen[];
extern WordTable4 ui_player_widgets_screens;

// On first use register the four blocks `ui_player_widgets_first_screen`, `ui_player_widgets_second_screen`, `ui_player_widgets_third_screen` and
// `ui_player_widgets_fourth_screen` through `gui_screen_init` (with the callbacks `ui_player_widgets_create_forward`,
// `ui_widgets_destroy_forward`, `ui_player_widgets_update`), each guarded by its own flag, then return word
// index of the table `ui_player_widgets_screens`.
s32 ui_player_widgets_screen_get(s32 index) {
    WordTable4 copy;
    if (ui_player_widgets_first_screen_initialized == 0) {
        gui_screen_init(ui_player_widgets_first_screen, (void *)ui_player_widgets_create_forward, (void *)ui_widgets_destroy_forward,
                      (void *)ui_player_widgets_update, 0, 0);
        ui_player_widgets_first_screen_initialized = 1;
    }
    if (ui_player_widgets_second_screen_initialized == 0) {
        gui_screen_init(ui_player_widgets_second_screen, (void *)ui_player_widgets_create_forward, (void *)ui_widgets_destroy_forward,
                      (void *)ui_player_widgets_update, 0, 0);
        ui_player_widgets_second_screen_initialized = 1;
    }
    if (ui_player_widgets_third_screen_initialized == 0) {
        gui_screen_init(ui_player_widgets_third_screen, (void *)ui_player_widgets_create_forward, (void *)ui_widgets_destroy_forward,
                      (void *)ui_player_widgets_update, 0, 0);
        ui_player_widgets_third_screen_initialized = 1;
    }
    if (ui_player_widgets_fourth_screen_initialized == 0) {
        gui_screen_init(ui_player_widgets_fourth_screen, (void *)ui_player_widgets_create_forward, (void *)ui_widgets_destroy_forward,
                      (void *)ui_player_widgets_update, 0, 0);
        ui_player_widgets_fourth_screen_initialized = 1;
    }
    copy = ui_player_widgets_screens;
    return copy.f0[index];
}
