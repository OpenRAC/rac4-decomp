#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x2F10];
    s32 f2F10;
} Type1;

typedef struct {
    u8 pad[0x78];
    s32 f78[16][4];
} Type2;

extern void func_00497980(s32 arg0);
extern void pause_menu_format_percent_row(s32 context);
extern s32 gui_context_current(void);
extern Type1 *local_hero_get(s32 arg0);

extern s32 control_layout[];
extern Type2 D_00171D38;
extern s32 camera_turn_speed_setting[][10];

/* Increments the selected option value by 8 up to 64 (wrapping to 0), copies it to the context table, and refreshes UI. */
void func_004B7890(void) {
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
    D_00171D38.f78[option][context] = camera_turn_speed_setting[option][category];
    func_00497980(0x10);
    pause_menu_format_percent_row(context);
}
