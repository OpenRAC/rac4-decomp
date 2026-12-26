#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern f32 ui_value_approach_quick(void *value, s32 target);
extern void ui_window_draw(s32 a, s32 b);
extern s32 gui_context_current(void);
extern u8 ui_full_screen_windows_short[];
extern u8 ui_player_windows_short[];

/* Eases the values of the current context's two windows and redraws those that changed. */
void ui_windows_update(void) {
    s32 i;
    s32 context;
    u8 *base;
    s32 table;
    u8 *window;
    s32 active;
    s32 hit;
    s32 shared;

    i = 0;
    shared = 4;
    context = gui_context_current();
    table = (s32)ui_full_screen_windows_short;
    base = ui_player_windows_short + (context << 9);
    do {
        if (context == shared) {
            window = (u8 *)(i * 0x3C + table);
        } else {
            window = base + i * 0x3C;
        }
        if (*(f32 *)(window + 0x38) != 0.0f || *(u8 *)(window + 0x34) != 0) {
            hit = (ui_value_approach_quick(window, 1) != 0.0f);
            active = hit;
            hit = (ui_value_approach_quick(window + 0x38, *(u8 *)(window + 0x34)) != 0.0f);
            hit = hit | active;
            active = hit != 0;
            hit = (ui_value_approach_quick(window + 0x28, *(u8 *)(window + 0x24)) != 0.0f);
            hit = hit | active;
            active = hit != 0;
            hit = (ui_value_approach_quick(window + 0x30, *(u8 *)(window + 0x2C)) != 0.0f);
            if (hit | active) {
                ui_window_draw(context, i);
            }
        }
        i++;
    } while (i < 2);
}
