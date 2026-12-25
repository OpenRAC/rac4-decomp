#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern s32 control_layout[];
extern s32 camera_turn_speed_setting[][10];
typedef struct Stats {
    u8 pad0[0x78];
    s32 level[1][4];
} Stats;
extern Stats D_00171DB8;
extern s32 func_00506BB8(void);
extern u8 *func_00511CC0(s32);
extern void func_004985F0(s32);
extern void pause_menu_format_percent_row(s32);

// weapon level
void func_004B8780(void) {
    s32 i;
    s32 w;
    s32 lvl;

    i = func_00506BB8();
    w = *(s32 *)(func_00511CC0(i) + 0x2F10);
    lvl = control_layout[w];
    if (camera_turn_speed_setting[lvl][w] == 0x40) {
        camera_turn_speed_setting[lvl][w] = 0;
    } else {
        camera_turn_speed_setting[lvl][w] += 8;
        if (camera_turn_speed_setting[lvl][w] > 0x40) {
            camera_turn_speed_setting[lvl][w] = 0x40;
        }
    }
    D_00171DB8.level[lvl][i] = camera_turn_speed_setting[lvl][w];
    func_004985F0(0x10);
    pause_menu_format_percent_row(i);
}
