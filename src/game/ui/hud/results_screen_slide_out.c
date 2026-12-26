#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 step;
    u8 pad4[0x7C];
    s32 unk80;
    u8 pad84[0xDC];
    u8 step_started;
} ResultsScreen;

extern s32 challenge_new_level_mask(void);
extern s32 challenge_new_special_mask(void);
extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void ui_play_sound(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void results_screen_release_images(void);
extern s32 gui_element_set_position(s32, f32, f32);
extern void gui_element_get_position(s32, void *, f32 *);
extern s32 results_screen_widgets;
extern ResultsScreen results_screen_state;

/* If either reward mask is nonzero, slides the summary panels off screen and releases the stat
   sounds before the reward steps. */
void results_screen_slide_out(void) {
    f32 sp0;
    f32 sp4;
    s32 moving;

    if (challenge_new_level_mask() == 0 && challenge_new_special_mask() == 0) {
        results_screen_state.step_started = 0;
        results_screen_state.step++;
        return;
    }
    moving = 0;
    if (results_screen_state.unk80 != 0) {
        gui_element_get_position(ui_id_offset(&results_screen_widgets, 7), &sp0, &sp4);
        if (math_approach_fraction(&sp4, 0.22999999f, 0.3f, 0.01f) != 0.0f) {
            moving = 1;
            gui_element_set_position(ui_id_offset(&results_screen_widgets, 7), sp0, sp4);
        }
        if (moving == 0) {
            results_screen_release_images();
            results_screen_state.unk80 = 0;
            results_screen_state.step_started = 0;
            results_screen_state.step++;
        }
    } else {
        if (results_screen_state.step_started == 0) {
            results_screen_state.step_started = 1;
            ui_play_sound(0x2D);
        }
        gui_element_get_position(ui_id_offset(&results_screen_widgets, 0xF), &sp0, &sp4);
        if (math_approach_fraction(&sp0, 1.35f, 0.3f, 0.01f) != 0.0f) {
            moving = 1;
            gui_element_set_position(ui_id_offset(&results_screen_widgets, 0xF), sp0, sp4);
        }
        gui_element_get_position(ui_id_offset(&results_screen_widgets, 1), &sp0, &sp4);
        if (math_approach_fraction(&sp4, 0.7f, 0.3f, 0.01f) != 0.0f) {
            moving = 1;
            gui_element_set_position(ui_id_offset(&results_screen_widgets, 1), sp0, sp4);
        }
        if (moving == 0) {
            results_screen_state.step_started = 0;
            results_screen_state.unk80 = 1;
        }
    }
}
