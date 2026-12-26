#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

extern float D_L01_0021E8DC;
extern float camera_blend_weights_full;
extern void screen_fade_to_black(s32 count, s32 flag);

void func_L01_00636C58(void) {
    D_L01_0021E8DC = 1.2f;
    if (camera_blend_weights_full < 1.0f) {
        screen_fade_to_black(5, 1);
    }
}
