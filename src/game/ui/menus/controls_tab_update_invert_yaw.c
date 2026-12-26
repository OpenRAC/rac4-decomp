#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

// D_0021F840 and `controls_tab_invert_yaw_text_ids` must be defined in this translation unit (retail reaches them through
// $gp outside a delay slot); D_0021F840 is also defined in src/game/ui/menus/controls_tab_update_turn_speed.c, so landing this
// means putting both functions in one file.

typedef struct {
    u8 prefix[0x2F10];
    s32 slot;
} Player;
extern s32 gui_context_current(void);
extern Player *local_hero_get(s32 arg0);
extern void ui_play_sound(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 text_get(s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 is_online_game;
extern s32 D_0021EDD8;
s32 D_0021F840 = 0;
s32 controls_tab_invert_yaw_text_ids[2] = { 0x192, 0x193 };
extern s32 control_layout[];
extern s32 control_invert_yaw_options[][4];
extern s32 camera_invert_yaw[][10];
extern s32 options_menu_page;
extern s32 controls_tab_invert_yaw_element_id[];

/* Sets the text of the second option row from the current layout's setting in `camera_invert_yaw`,
   flipping the setting first when the argument is nonzero. */
void controls_tab_update_invert_yaw(s32 toggle) {
    s32 character;
    s32 player;
    s32 v;
    s32 t;
    s32 *saved;
    s32 *live;

    player = gui_context_current();
    character = local_hero_get((is_online_game == 0 && D_0021EDD8 == 1) ? (D_0021F840 != 1) : player)->slot;
    saved = &camera_invert_yaw[control_layout[character]][character];
    live = &control_invert_yaw_options[control_layout[character]][character];
    if (toggle) {
        v = (*saved & 1) ^ 1;
        *live = v;
        *saved = v;
        ui_play_sound(0x10);
    }
    t = ui_id_offset(&options_menu_page, controls_tab_invert_yaw_element_id[0]);
    gui_element_set_text(t, text_get(controls_tab_invert_yaw_text_ids[*saved]));
}
