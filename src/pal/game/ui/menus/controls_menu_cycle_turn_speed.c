#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern s32 control_layout[];
extern s32 camera_turn_speed_setting[][10];
typedef struct Stats {
    u8 pad0[0x78];
    s32 level[1][4];
} Stats;
extern Stats game_settings;
extern s32 gui_context_current_pal(void);
extern u8 *local_hero_get_pal(s32);
extern void ui_play_sound(s32);
extern void pause_menu_format_percent_row(s32);

// weapon level
void controls_menu_cycle_turn_speed(void) {
    s32 i;
    s32 w;
    s32 lvl;

    i = gui_context_current_pal();
    w = *(s32 *)(local_hero_get_pal(i) + 0x2F10);
    lvl = control_layout[w];
    if (camera_turn_speed_setting[lvl][w] == 0x40) {
        camera_turn_speed_setting[lvl][w] = 0;
    } else {
        camera_turn_speed_setting[lvl][w] += 8;
        if (camera_turn_speed_setting[lvl][w] > 0x40) {
            camera_turn_speed_setting[lvl][w] = 0x40;
        }
    }
    game_settings.level[lvl][i] = camera_turn_speed_setting[lvl][w];
    ui_play_sound(0x10);
    pause_menu_format_percent_row(i);
}
