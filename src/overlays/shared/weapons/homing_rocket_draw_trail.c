#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 homing_rocket_trail_profile[];
extern s32 draw_camera_short;
extern void trail_draw(void *arg0, void *arg1);

// Set the setup fields at `homing_rocket_trail_profile` and call `trail_draw` for the object's linked data.
void homing_rocket_draw_trail(u8 *object) {
    s32 t;
    u8 *a1;

    if (object == 0) {
        return;
    }
    t = object[0x20];
    if (t == 0xFE) {
        return;
    }
    if (t == 0xFD) {
        return;
    }
    a1 = *(u8 **)(object + 0xAC);
    if (a1 == 0) {
        return;
    }
    homing_rocket_trail_profile[4] = 0xF05040;
    homing_rocket_trail_profile[15] = 0x40807870;
    homing_rocket_trail_profile[6] = 0x585450;
    trail_draw(&draw_camera_short, a1 + 0x2B0);
}
