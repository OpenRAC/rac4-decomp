#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 prefix[0x2F10];
    s32 slot;
} Player;
extern s32 gui_context_current(void);
extern Player *local_hero_get(s32 arg0);
extern void ui_play_sound(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_element_set_fill_fraction(s32, s32, s32, f32, f32);
extern s32 is_online_game;
extern s32 D_0021EDD8;
s32 D_0021F840 = 0;
extern s32 control_layout[];
extern struct { u8 pad[0x78]; s32 a[1][4]; } game_settings;
extern s32 camera_turn_speed_setting[][10];
extern s32 options_menu_page;

/* Moves the current layout's 0 to 64 slider by four per step of the argument, playing sound 4 at
   the limits, and redraws its bar. */
void controls_tab_update_turn_speed(s32 step)
{
    s32 character;
    s32 v;
    s32 a;
    s32 b;
    s32 player;

    player = gui_context_current();
    character = local_hero_get((is_online_game == 0 && D_0021EDD8 == 1) ? (D_0021F840 != 1) : player)->slot;
    if (step) {
        if ((u32)(camera_turn_speed_setting[control_layout[character]][character] += step * 4) > 64) {
            ui_play_sound(4);
        } else {
            ui_play_sound(0x11);
        }
        v = camera_turn_speed_setting[control_layout[character]][character];
        if (v > 64) {
            v = 64;
        }
        if (v < 0) {
            v = 0;
        }
        camera_turn_speed_setting[control_layout[character]][character] = v;
        game_settings.a[control_layout[character]][character] = v;
    }
    a = ui_id_offset(&options_menu_page, 0x12);
    b = ui_id_offset(&options_menu_page, 0x17);
    gui_element_set_fill_fraction(a, b, 0, camera_turn_speed_setting[control_layout[character]][character] * 0.015625f, 0.0f);
}
