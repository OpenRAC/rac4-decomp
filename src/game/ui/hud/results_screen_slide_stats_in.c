#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 step;
    u8 pad4[0x80];
    s32 row_count;
    u8 pad88[0xD8];
    u8 step_started;
} ResultsScreen;

extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void ui_play_sound(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_position(s32, f32, f32);
extern void gui_element_get_position(s32, void *, f32 *);
extern s32 results_screen_widgets;
extern ResultsScreen results_screen_state;

/* When there are stat rows, slides panel 7 to the middle of the screen before advancing. */
void results_screen_slide_stats_in(void) {
    f32 sp0;
    f32 sp4;

    if (results_screen_state.row_count == 0) {
        results_screen_state.step++;
        return;
    }
    {
        if (results_screen_state.step_started == 0) {
            results_screen_state.step_started = 1;
            ui_play_sound(0x2A);
        }
        gui_element_get_position(ui_id_offset(&results_screen_widgets, 7), &sp0, &sp4);
        if (math_approach_fraction(&sp4, 0.5f, 0.3f, 0.01f) != 0.0f) {
            gui_element_set_position(ui_id_offset(&results_screen_widgets, 7), sp0, sp4);
            return;
        }
        ui_play_sound(0x37);
        results_screen_state.step_started = 0;
    }
    results_screen_state.step++;
}
