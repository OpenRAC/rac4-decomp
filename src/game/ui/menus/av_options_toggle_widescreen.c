#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 game_settings[];
extern s32 D_003D9598[];
extern s32 av_options_page_short;
extern u8 av_options_choice_texts_short[];
extern void ui_play_sound(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_element_set_text(s32, s32);

/* Toggles byte 0xB3 of `game_settings` when arg0 is set, then passes a 0x30-byte slot of `av_options_choice_texts_short` to `gui_element_set_text`. */
void av_options_toggle_widescreen(s32 arg0) {
    if (arg0 != 0) {
        game_settings[0xB3] = (u8)(game_settings[0xB3] == 0);
        ui_play_sound(0x10);
    }
    gui_element_set_text(ui_id_offset(&av_options_page_short, D_003D9598[0]), (s32)(game_settings[0xB3] * 0x30 + av_options_choice_texts_short));
}
