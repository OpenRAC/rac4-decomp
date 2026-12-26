#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 step;
    u8 pad4[0x80];
    s32 unk84;
    u8 pad88[0xD8];
    u8 step_started;
} ResultsScreen;
extern ResultsScreen results_screen_state;
extern s32 D_002214D0;
extern s32 results_screen_widgets;
extern s32 ui_id_offset(s32 *arg0, s32 arg1);

extern u32 mission_voice_stream;

extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void ui_play_sound(s32 sound);
extern s32 gui_element_set_position(s32 handle, f32 x, f32 y);
extern s32 gui_element_get_position(s32 handle, f32 *x, f32 *y);
extern s32 voice_stream_stop(void *manager, u32 id, f32 duration);
extern s32 voice_stream_get_state(s32 unused, s32 id, s32 *out);
extern void ui_player_set_mode(s32 arg0, s32 arg1);

/* Slide items 7, 15 and 1 to their targets; once none moved and the request check returns 0, advance the menu state. */
void results_screen_close_panels(void)
{
    f32 x;
    f32 y;
    s32 busy = 0;

    if (results_screen_state.step_started == 0) {
        results_screen_state.step_started = 1;
        ui_play_sound(0x2D);
        voice_stream_stop(&D_002214D0, mission_voice_stream, 0.5f);
    }
    gui_element_get_position(ui_id_offset(&results_screen_widgets, 7), &x, &y);
    if (math_approach_fraction(&x, -0.5f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        gui_element_set_position(ui_id_offset(&results_screen_widgets, 7), x, y);
    }
    gui_element_get_position(ui_id_offset(&results_screen_widgets, 0xF), &x, &y);
    if (math_approach_fraction(&x, 1.35f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        gui_element_set_position(ui_id_offset(&results_screen_widgets, 0xF), x, y);
    }
    gui_element_get_position(ui_id_offset(&results_screen_widgets, 1), &x, &y);
    if (math_approach_fraction(&y, 0.7f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        gui_element_set_position(ui_id_offset(&results_screen_widgets, 1), x, y);
    }
    if (voice_stream_get_state((s32)&D_002214D0, mission_voice_stream, NULL) != 0) {
        busy = 1;
    }
    if (busy == 0) {
        results_screen_state.step_started = 0;
        results_screen_state.step++;
        ui_player_set_mode(0, 0);
    }
}
