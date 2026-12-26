#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_0061F260(s32);
extern s32 func_006294E0(s32 *, s32);
extern void gui_element_set_text_level(s32, s32);
extern u8 game_settings[];
extern s32 D_004CA5E0[];
extern s32 av_options_page;
extern u8 option_toggle_text_levels[];
/* Toggles a flag byte when arg0 is nonzero, then calls `gui_element_set_text_level` with a table entry selected by that flag. */
void func_L00_00642310(s32 arg0) {
    if (arg0 != 0) {
        game_settings[5] = (u8) (game_settings[5] == 0);
        func_0061F260(0x10);
    }
    gui_element_set_text_level(func_006294E0(&av_options_page, D_004CA5E0[0]), (s32) (option_toggle_text_levels + game_settings[5] * 0x30));
}
