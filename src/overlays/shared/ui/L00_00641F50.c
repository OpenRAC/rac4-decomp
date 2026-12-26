#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 game_settings[];
extern s32 D_004CA568[];
extern s32 av_options_page;
extern u8 option_toggle_text_levels[];
extern void func_0061F260(s32 arg0);
extern s32 func_006294E0(s32 *arg0, s32 arg1);
extern void gui_element_set_text_level(s32, void *, s32);

/* Toggles byte 6 of `game_settings` when arg0 is set, then passes a 0x30-byte slot of `option_toggle_text_levels` to `gui_element_set_text_level`. */
void func_L00_00641F50(s32 arg0) {
    if (arg0 != 0) {
        game_settings[6] = (u8)(game_settings[6] == 0);
        func_0061F260(0x10);
    }
    gui_element_set_text_level(func_006294E0(&av_options_page, D_004CA568[0]), game_settings[6] * 0x30 + option_toggle_text_levels, 0x30);
}
