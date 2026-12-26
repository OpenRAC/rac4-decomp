#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 step;
    u8 pad4[0x160 - 4];
    u8 step_started;
    u8 pad161[3];
    s32 unlock_count;
} ResultsScreenState;

extern ResultsScreenState results_screen_state;
extern u8 results_screen_widgets;

s32 ui_id_offset(void *, s32);
void gui_element_get_position(s32, f32 *, f32 *);
f32 math_approach_fraction(f32 *, f32, f32, f32);
void gui_element_set_position(s32, f32, f32);

/* Slides panel 7 toward y 0.23 when there are unlocks to show, then advances to the next step. */
void results_screen_slide_stats_up(void) {
    f32 sp0;
    f32 sp4;

    if (results_screen_state.unlock_count != 0) {
        gui_element_get_position(ui_id_offset(&results_screen_widgets, 7), &sp0, &sp4);
        if (math_approach_fraction(&sp4, 0.22999999f, 0.3f, 0.01f) != 0.0f) {
            gui_element_set_position(ui_id_offset(&results_screen_widgets, 7), sp0, sp4);
        } else {
            results_screen_state.step_started = 0;
            results_screen_state.step++;
        }
    } else {
        results_screen_state.step_started = 0;
        results_screen_state.step++;
    }
}
