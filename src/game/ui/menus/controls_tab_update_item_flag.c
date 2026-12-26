#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern void ui_play_sound(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(s32, const char *);
extern const char *text_get(s32);
extern u8 D_0021EE18;
extern s32 is_online_game;
extern s32 D_0021EDD8;
s32 D_0021F840 = 0;
extern u8 *first_player_pad;
typedef struct { u8 p[0xB4]; u8 item_toggles[1]; } GameSettings;
extern GameSettings game_settings[];
extern s32 options_menu_page;
extern s32 controls_tab_item_flag_element_id[];
s32 controls_tab_item_toggle_text_ids[2] = {
    0x14F1, 0x14F0};

/* Sets the On/Off text of the row for the current profile's group and item, flipping the flag
   first when the argument is nonzero. */
void controls_tab_update_item_flag(s32 toggle)
{
    s32 item;
    s32 p;
    s32 player;
    u8 *profile;

    player = gui_context_current();
    if (D_0021EE18 != 0) {
        profile = first_player_pad;
    } else {
        profile = *(u8 **)((u8 *)local_hero_get((is_online_game == 0 && D_0021EDD8 == 1) ? (D_0021F840 != 1) : player) + 0x2F00);
    }
    item = profile[0x54C] * 4 + profile[0x558];
    if (toggle) {
        game_settings[0].item_toggles[item] = !game_settings[0].item_toggles[item];
        ui_play_sound(16);
    }
    p = ui_id_offset(&options_menu_page, controls_tab_item_flag_element_id[0]);
    gui_element_set_text(p, text_get(controls_tab_item_toggle_text_ids[game_settings[0].item_toggles[item]]));
}
