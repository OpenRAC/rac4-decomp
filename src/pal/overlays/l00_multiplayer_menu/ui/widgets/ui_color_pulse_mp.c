#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 frame_counter_full;
extern s32 pulse_counts[2];
extern s32 pulse_last_frames[2];

extern f32 math_cos(f32);
extern u32 color_mix_pal(u32, u32, f32);

/* Returns a color blended between color_b and a by a pulse that runs on the frame counter: a triangle
   wave (mode 0), a sine to the fourth power (mode 1) or a fixed half. slot picks one of two
   counters and reset restarts it. */
u32 ui_color_pulse_mp(u32 color_a, u32 color_b, s32 period, s32 slot, s32 reset, s32 mode) {
    s32 *last = &pulse_last_frames[slot];
    s32 *count = &pulse_counts[slot];
    s32 n;
    s32 m;
    f32 blend;

    if (*last != frame_counter_full) {
        *last = frame_counter_full;
        (*count)++;
    }
    if (reset) {
        *count = 0;
    }
    n = (period * 5 + 2) / 6;
    switch (mode) {
    case 0:
        m = *count % (n * 2);
        if (m >= n) {
            blend = 1.0f - (f32)(m - n) / (f32)n;
        } else {
            blend = (f32)m / (f32)n;
        }
        break;
    case 1:
        blend = math_cos((f32)(*count % n) / (f32)n * 3.1415925f);
        blend = blend * blend;
        blend = blend * blend;
        break;
    default:
        blend = 0.5f;
        break;
    }
    return color_mix_pal(color_b, color_a, blend);
}
