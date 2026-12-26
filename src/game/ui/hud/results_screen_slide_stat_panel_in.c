#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 step;
    u8 pad4[0x78];
    s32 hold_frames;
    u8 pad80[4];
    s32 row_count;
    u8 pad88[0xD8];
    u8 step_started;
} ResultsScreen;

extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void ui_play_sound(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_get_position(s32 handle, float *a, float *b);
extern s32 results_screen_widgets;
extern ResultsScreen results_screen_state;

/* Skip the hidden panel or move item 15 into position for the 20-tick hold. */
void results_screen_slide_stat_panel_in(void)
{
    f32 x;
    f32 y;

    if (results_screen_state.row_count == 0) {
        results_screen_state.step_started = 0;
        results_screen_state.step++;
        return;
    }
    if (results_screen_state.step_started == 0) {
        results_screen_state.step_started = 1;
        ui_play_sound(0x2E);
    }
    gui_element_get_position(ui_id_offset(&results_screen_widgets, 0xF), &x, &y);
    if (math_approach_fraction(&x, 0.5f, 0.3f, 0.01f) != 0.0f) {
        gui_element_set_position(ui_id_offset(&results_screen_widgets, 0xF), x, y);
        return;
    }
    results_screen_state.hold_frames = 0x14;
    results_screen_state.step_started = 0;
    results_screen_state.step++;
}
