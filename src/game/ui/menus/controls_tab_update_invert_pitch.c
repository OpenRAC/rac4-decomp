#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Hero {
    u8 pad0[0x2F10];
    s32 player_index;
} Hero;

s32 D_0021F840 = 0;
s32 controls_tab_invert_pitch_text_ids[2] = { 0 };
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 control_layout[];
extern s32 player_control_options[][4];
extern s32 camera_invert_pitch[][10];
extern s32 options_menu_page;
extern s32 controls_tab_invert_pitch_element_id[];
extern s32 text_get(s32);
extern void ui_play_sound(s32);
extern s32 ui_id_offset(s32 *, s32);
extern void gui_element_set_text(s32, s32);
extern s32 gui_context_current(void);
extern Hero *local_hero_get(s32);

/* Sets the text of the first option row from the current layout's setting in `camera_invert_pitch`,
   flipping the setting first when the argument is nonzero. */
void controls_tab_update_invert_pitch(s32 toggle) {
    s32 player;
    s32 character;
    s32 layout;
    s32 *saved;
    s32 *live;
    s32 t;
    s32 s;

    player = gui_context_current();
    character = local_hero_get((is_online_game == 0 && D_0021EDD8 == 1) ? D_0021F840 != 1 : player)->player_index;
    layout = control_layout[character];
    saved = &camera_invert_pitch[layout][character];
    live = &player_control_options[layout][character];
    if (toggle != 0) {
        t = (*saved & 1) ^ 1;
        *live = t;
        *saved = t;
        ui_play_sound(0x10);
    }
    s = ui_id_offset(&options_menu_page, controls_tab_invert_pitch_element_id[0]);
    gui_element_set_text(s, text_get(controls_tab_invert_pitch_text_ids[*saved]));
}
