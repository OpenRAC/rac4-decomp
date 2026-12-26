#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 step;
    u8 pad4[0x78];
    s32 hold_timer;
    u8 pad80[4];
    s32 unk84;
    u8 pad88[0xD8];
    u8 step_started;
} ResultsScreenState;

extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void ui_play_sound(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_get_position(s32 handle, float *a, float *b);
extern s32 results_screen_widgets;
extern ResultsScreenState results_screen_state;

/* Move item 7 to its target and start the 60-tick hold. */
void results_screen_slide_intro_in(void)
{
    f32 x;
    f32 y;

    if (results_screen_state.step_started == 0) {
        results_screen_state.step_started = 1;
        ui_play_sound(0x2A);
    }
    gui_element_get_position(ui_id_offset(&results_screen_widgets, 7), &x, &y);
    if (math_approach_fraction(&x, 0.5f, 0.3f, 0.01f) != 0.0f) {
        gui_element_set_position(ui_id_offset(&results_screen_widgets, 7), x, y);
        return;
    }
    ui_play_sound(0x36);
    results_screen_state.hold_timer = 0x3C;
    results_screen_state.step_started = 0;
    results_screen_state.step++;
}
