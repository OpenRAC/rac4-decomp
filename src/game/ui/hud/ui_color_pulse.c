#include "common.h"
#include "names/game.h"

extern f32 ui_pulse_wave(f32, f32, f32, f32);
extern s32 color_mix(s32, s32, f32);

/* Advances a timer by x and returns the color between the two given ones at the pulse value
   (start 0.5, hold 0.2, ramp 0.3). */
s32 ui_color_pulse(f32 *timer, s32 color_a, s32 color_b, f32 delta_time)
{
    f32 t = *timer + delta_time;
    *timer = t;
    return color_mix(color_a, color_b, ui_pulse_wave(t, 0.5f, 0.2f, 0.3f));
}
