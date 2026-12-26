#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 game_settings[];
extern s32 av_options_widescreen_tab_item_id_level[];
extern s32 av_options_page;
extern u8 option_toggle_text_levels[];
extern void func_0061F260(s32 arg0);
extern s32 func_006294E0(s32 *arg0, s32 arg1);
extern void gui_element_set_text_level(s32, s32);

/* Toggles byte 0xB3 of `game_settings` when arg0 is set, then passes a 0x30-byte slot of `option_toggle_text_levels` to `gui_element_set_text_level`. */
void av_options_toggle_widescreen_level(s32 arg0) {
    if (arg0 != 0) {
        game_settings[0xB3] = (u8)(game_settings[0xB3] == 0);
        func_0061F260(0x10);
    }
    gui_element_set_text_level(func_006294E0(&av_options_page, av_options_widescreen_tab_item_id_level[0]), (s32)(game_settings[0xB3] * 0x30 + option_toggle_text_levels));
}
