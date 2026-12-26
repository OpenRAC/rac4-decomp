#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void ui_overlays_update(void);

s32 ui_overlay_first_screen_ready = 0;
s32 ui_overlay_second_screen_ready = 0;
s32 ui_overlay_third_screen_ready = 0;
s32 ui_overlay_fourth_screen_ready = 0;
extern u8 ui_overlay_first_screen[];
extern u8 ui_overlay_second_screen[];
extern u8 ui_overlay_third_screen[];
extern u8 ui_overlay_fourth_screen[];
extern WordTable4 ui_overlay_screens;

// On first use register the four blocks `ui_overlay_first_screen`, `ui_overlay_second_screen`, `ui_overlay_third_screen` and
// `ui_overlay_fourth_screen` through `gui_screen_init` (with the callback `ui_overlays_update`), each
// guarded by its own flag, then return word index of the table `ui_overlay_screens`.
s32 ui_overlay_screen_get(s32 index) {
    WordTable4 copy;
    if (ui_overlay_first_screen_ready == 0) {
        gui_screen_init(ui_overlay_first_screen, 0, 0, (void *)ui_overlays_update, 0, 0);
        ui_overlay_first_screen_ready = 1;
    }
    if (ui_overlay_second_screen_ready == 0) {
        gui_screen_init(ui_overlay_second_screen, 0, 0, (void *)ui_overlays_update, 0, 0);
        ui_overlay_second_screen_ready = 1;
    }
    if (ui_overlay_third_screen_ready == 0) {
        gui_screen_init(ui_overlay_third_screen, 0, 0, (void *)ui_overlays_update, 0, 0);
        ui_overlay_third_screen_ready = 1;
    }
    if (ui_overlay_fourth_screen_ready == 0) {
        gui_screen_init(ui_overlay_fourth_screen, 0, 0, (void *)ui_overlays_update, 0, 0);
        ui_overlay_fourth_screen_ready = 1;
    }
    copy = ui_overlay_screens;
    return copy.f0[index];
}
