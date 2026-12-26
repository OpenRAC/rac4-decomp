#include "common.h"
#include "pal/menu_context.h"
#include "pal/menu_flow.h"
#include "pal/global_002215D0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u32 mission_voice_stream;

extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void ui_play_sound_ntsc(s32 sound);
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

    if (results_screen_state.started == 0) {
        results_screen_state.started = 1;
        ui_play_sound_ntsc(0x2D);
        voice_stream_stop(&D_002215D0__pal, mission_voice_stream, 0.5f);
    }
    gui_element_get_position(ui_id_offset(&D_L00_002228D8, 7), &x, &y);
    if (math_approach_fraction(&x, -0.5f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        gui_element_set_position(ui_id_offset(&D_L00_002228D8, 7), x, y);
    }
    gui_element_get_position(ui_id_offset(&D_L00_002228D8, 0xF), &x, &y);
    if (math_approach_fraction(&x, 1.35f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        gui_element_set_position(ui_id_offset(&D_L00_002228D8, 0xF), x, y);
    }
    gui_element_get_position(ui_id_offset(&D_L00_002228D8, 1), &x, &y);
    if (math_approach_fraction(&y, 0.7f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        gui_element_set_position(ui_id_offset(&D_L00_002228D8, 1), x, y);
    }
    if (voice_stream_get_state((s32)&D_002215D0__pal, mission_voice_stream, NULL) != 0) {
        busy = 1;
    }
    if (busy == 0) {
        results_screen_state.started = 0;
        results_screen_state.state++;
        ui_player_set_mode(0, 0);
    }
}
