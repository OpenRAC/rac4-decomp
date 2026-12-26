/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern f32 math_sin(f32);
extern s32 color_mix_pal(s32, s32, f32);

void moby_pulse_color(u8 *object, s32 red_base, s32 green_base, s32 blue_base, s32 alpha, s32 red_swing, s32 green_swing, s32 blue_swing, s32 period) STACK_ARGS;

/* Pulses the colour of an object: a sine of the given period (in frames of 60 Hz) moves each channel around its base value plus half its
 * swing, and the object's colour goes 6% of the way there. */
void moby_pulse_color(u8 *object, s32 red_base, s32 green_base, s32 blue_base, s32 alpha, s32 red_swing, s32 green_swing, s32 blue_swing, s32 period)
{
    s32 frames = (period * 5 + 2) / 6;
    f32 phase = (f32)(game_frame_count % frames) / (f32)frames;
    f32 wave = math_sin((phase + phase) * 3.1415927f + -3.1415927f);

    blue_base += (s32)(wave * (f32)blue_swing) + blue_swing / 2;
    green_base += (s32)(wave * (f32)green_swing) + green_swing / 2;
    red_base += (s32)(wave * (f32)red_swing) + red_swing / 2;
    *(s32 *)(object + 0x60) = color_mix_pal(*(s32 *)(object + 0x60), (alpha << 24) | (blue_base << 16) | (green_base << 8) | red_base, 0.060000002f);
}
