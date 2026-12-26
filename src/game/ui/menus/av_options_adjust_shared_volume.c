#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 game_settings[];
extern s32 av_options_page;
extern void ui_play_sound(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_element_set_fill_fraction(s32, s32, s32, f32, f32);

/* Adds the step (102 units each) to the setting at +0x10 of `game_settings`, clamped to 0 to 1024,
   and redraws its bar; probably a volume. */
void av_options_adjust_shared_volume(s32 step) {
    s32 bar;
    if (step != 0) {
        game_settings[4] += (s32)((f32)step * 102.4f);
        if (game_settings[4] > 0x400 || game_settings[4] < 0) {
            ui_play_sound(4);
        } else {
            ui_play_sound(0x11);
        }
        {
            s32 v = game_settings[4];
            if (v > 0x400) {
                v = 0x400;
            }
            if (v < 0) {
                v = 0;
            }
            game_settings[4] = v;
        }
    }
    bar = ui_id_offset(&av_options_page, 0x1C);
    gui_element_set_fill_fraction(bar, ui_id_offset(&av_options_page, 0x1D), 0, (f32)game_settings[4] * 0.0009765625f, 0.0f);
}
