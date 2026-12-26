#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x2F10];
    s32 f2F10;
} Hero;

typedef struct {
    u8 pad[0x78];
    s32 turn_speeds[16][4];
} GameSettings;

extern void ui_play_sound(s32 arg0);
extern void pause_menu_format_percent_row(s32 context);
extern s32 gui_context_current(void);
extern Hero *local_hero_get(s32 arg0);

extern s32 control_layout[];
extern GameSettings game_settings;
extern s32 camera_turn_speed_setting[][10];

/* Increments the selected option value by 8 up to 64 (wrapping to 0), copies it to the context table, and refreshes UI. */
void controls_menu_cycle_turn_speed(void) {
    s32 context = gui_context_current();
    s32 category = local_hero_get(context)->f2F10;
    s32 option = control_layout[category];

    if (camera_turn_speed_setting[option][category] == 0x40) {
        camera_turn_speed_setting[option][category] = 0;
    } else {
        camera_turn_speed_setting[option][category] += 8;
        if (camera_turn_speed_setting[option][category] > 0x40) {
            camera_turn_speed_setting[option][category] = 0x40;
        }
    }
    game_settings.turn_speeds[option][context] = camera_turn_speed_setting[option][category];
    ui_play_sound(0x10);
    pause_menu_format_percent_row(context);
}
