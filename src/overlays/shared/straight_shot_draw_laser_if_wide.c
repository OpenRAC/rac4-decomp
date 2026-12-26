#include "common.h"
#include "names/levels.h"

extern f32 func_L00_005E6118(f32, f32);
void straight_shot_draw_laser(void *arg0, f32 arg1);

// Calls `straight_shot_draw_laser` with a computed value when the extension's float field is above 2.0.
void straight_shot_draw_laser_if_wide(void *arg0) {
    void *ext;

    ext = *(void **)((u8 *)arg0 + 0xAC);
    if (*(f32 *)((u8 *)ext + 0x2C) > 2.0f) {
        straight_shot_draw_laser(arg0, func_L00_005E6118(0.3f, 0.5f));
    }
}
