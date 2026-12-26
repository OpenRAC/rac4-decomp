#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct GameSettings {
    s32 f0, f4, f8, fC;
} GameSettings;
extern GameSettings game_settings[];
extern s32 av_options_page;
extern void ui_play_sound(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_element_set_fill_fraction(s32, s32, s32, f32, f32);

/* Adds the step (102 units each) to the setting at +0xC of `game_settings`, clamped to 0 to 1024, and
   redraws its bar; probably a volume. */
void av_options_adjust_group_1_volume(s32 step) {
    s32 bar;
    s32 value;
    if (step != 0) {
        game_settings[0].fC += (s32)((f32)step * 102.4f);
        if ((u32)game_settings[0].fC > 0x400) {
            ui_play_sound(4);
        } else {
            ui_play_sound(0x11);
        }
        value = game_settings[0].fC;
        if (value > 0x400) value = 0x400;
        if (value < 0) value = 0;
        game_settings[0].fC = value;
    }
    bar = ui_id_offset(&av_options_page, 0x1F);
    gui_element_set_fill_fraction(bar, ui_id_offset(&av_options_page, 0x20), 0, (f32)game_settings[0].fC * (1.0f / 1024.0f), 0.0f);
}
