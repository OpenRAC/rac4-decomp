#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void func_0049A668(void);
extern void ui_overlays_closing_update(void);

s32 ui_overlay_first_closing_screen_ready = 0;
s32 ui_overlay_second_closing_screen_ready = 0;
s32 ui_overlay_third_closing_screen_ready = 0;
s32 ui_overlay_fourth_closing_screen_ready = 0;
extern u8 ui_overlay_closing_first_screen[];
extern u8 ui_overlay_closing_second_screen[];
extern u8 ui_overlay_closing_third_screen[];
extern u8 ui_overlay_closing_fourth_screen[];
extern WordTable4 ui_overlay_closing_screens;

// On first use register the four blocks `ui_overlay_closing_first_screen`, `ui_overlay_closing_second_screen`, `ui_overlay_closing_third_screen` and
// `ui_overlay_closing_fourth_screen` through `gui_screen_init` (with the callbacks func_0049A668 and
// `ui_overlays_closing_update`), each guarded by its own flag, then return word index of the
// table `ui_overlay_closing_screens`.
s32 ui_overlay_closing_screen_get(s32 index) {
    WordTable4 copy;
    if (ui_overlay_first_closing_screen_ready == 0) {
        gui_screen_init(ui_overlay_closing_first_screen, 0, (void *)func_0049A668, (void *)ui_overlays_closing_update,
                      0, 0);
        ui_overlay_first_closing_screen_ready = 1;
    }
    if (ui_overlay_second_closing_screen_ready == 0) {
        gui_screen_init(ui_overlay_closing_second_screen, 0, (void *)func_0049A668, (void *)ui_overlays_closing_update,
                      0, 0);
        ui_overlay_second_closing_screen_ready = 1;
    }
    if (ui_overlay_third_closing_screen_ready == 0) {
        gui_screen_init(ui_overlay_closing_third_screen, 0, (void *)func_0049A668, (void *)ui_overlays_closing_update,
                      0, 0);
        ui_overlay_third_closing_screen_ready = 1;
    }
    if (ui_overlay_fourth_closing_screen_ready == 0) {
        gui_screen_init(ui_overlay_closing_fourth_screen, 0, (void *)func_0049A668, (void *)ui_overlays_closing_update,
                      0, 0);
        ui_overlay_fourth_closing_screen_ready = 1;
    }
    copy = ui_overlay_closing_screens;
    return copy.f0[index];
}
