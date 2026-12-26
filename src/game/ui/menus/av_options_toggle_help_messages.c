#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void ui_play_sound(s32);
extern s32 ui_id_offset(s32 *, s32);
extern void gui_element_set_text(s32, s32);
extern u8 game_settings[];
extern s32 D_003D95C0[];
extern s32 av_options_page_short;
extern u8 av_options_choice_texts_short[];
/* Toggles a flag byte when arg0 is nonzero, then calls `gui_element_set_text` with a table entry selected by that flag. */
void av_options_toggle_help_messages(s32 arg0) {
    if (arg0 != 0) {
        game_settings[5] = (u8) (game_settings[5] == 0);
        ui_play_sound(0x10);
    }
    gui_element_set_text(ui_id_offset(&av_options_page_short, D_003D95C0[0]), (s32) (av_options_choice_texts_short + game_settings[5] * 0x30));
}
