#include "pal/menu_context.h"

#include "pal/menu_flow.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern f32 math_approach_fraction_pal(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void ui_play_sound(s32 sound);
extern s32 gui_element_set_position(s32 handle, f32 x, f32 y);
extern s32 gui_element_get_position(s32 handle, f32 *x, f32 *y);

/* Move item 7 to its target and start the 60-tick hold. */
void results_screen_slide_intro_in(void)
{
    f32 x;
    f32 y;

    if (results_screen_state.started == 0) {
        results_screen_state.started = 1;
        ui_play_sound(0x2A);
    }
    gui_element_get_position(ui_id_offset(&D_L00_002228D8, 7), &x, &y);
    if (math_approach_fraction_pal(&x, 0.5f, 0.3f, 0.01f) != 0.0f) {
        gui_element_set_position(ui_id_offset(&D_L00_002228D8, 7), x, y);
        return;
    }
    ui_play_sound(0x36);
    results_screen_state.timer = 0x3C;
    results_screen_state.started = 0;
    results_screen_state.state++;
}

/* Skip the hidden panel or move item 15 into position for the 20-tick hold. */
void results_screen_slide_stat_panel_in(void)
{
    f32 x;
    f32 y;

    if (results_screen_state.entryCount == 0) {
        results_screen_state.started = 0;
        results_screen_state.state++;
        return;
    }
    if (results_screen_state.started == 0) {
        results_screen_state.started = 1;
        ui_play_sound(0x2E);
    }
    gui_element_get_position(ui_id_offset(&D_L00_002228D8, 0xF), &x, &y);
    if (math_approach_fraction_pal(&x, 0.5f, 0.3f, 0.01f) != 0.0f) {
        gui_element_set_position(ui_id_offset(&D_L00_002228D8, 0xF), x, y);
        return;
    }
    results_screen_state.timer = 0x14;
    results_screen_state.started = 0;
    results_screen_state.state++;
}
