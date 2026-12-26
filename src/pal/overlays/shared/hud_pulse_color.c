#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 math_sin(f32);
extern f32 angle_add_pal(f32, f32);
extern u32 color_mix_pal(u32, u32, f32);

// Advances the counter up to 20 and the angle by speed degrees per frame (1/50 s), then returns
// a colour from `color_mix_pal` whose alpha grows with the counter and whose blend follows the sine
// of the angle; with flag set it returns 0x600000FF instead.
u32 hud_pulse_color(f32 *angle, s32 *count, s32 flag, f32 speed) {
    s32 n = *count + 1;
    u32 alpha;
    u32 color;

    *count = n < 21 ? n : 20;
    *angle = angle_add_pal(*angle, speed * 0.017453292f * 0.020000001f);
    alpha = (*count * 5) << 24;
    color = color_mix_pal(alpha | 0xFF0F, alpha | 0xFFFFFF, math_sin(*angle) * 0.5f + 0.5f);
    if (flag) {
        color = 0x600000FF;
    }
    return color;
}
