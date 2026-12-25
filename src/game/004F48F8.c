/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

extern s32 D_0021DDB8;
extern f32 func_00453940(f32);
extern s32 func_00453C68(s32, s32, f32);

void func_004F48F8(u8 *object, s32 red_base, s32 green_base, s32 blue_base, s32 alpha, s32 red_swing, s32 green_swing, s32 blue_swing, s32 period) STACK_ARGS;

/* Pulses the colour of an object: a sine of the given period moves each channel around its base value plus half its
 * swing, and the object's colour goes 5% of the way there. */
void func_004F48F8(u8 *object, s32 red_base, s32 green_base, s32 blue_base, s32 alpha, s32 red_swing, s32 green_swing, s32 blue_swing, s32 period)
{
    f32 phase = (f32)(D_0021DDB8 % period) / (f32)period;
    f32 wave = func_00453940((phase + phase) * 3.1415927f + -3.1415927f);

    blue_base += (s32)(wave * (f32)blue_swing) + blue_swing / 2;
    green_base += (s32)(wave * (f32)green_swing) + green_swing / 2;
    red_base += (s32)(wave * (f32)red_swing) + red_swing / 2;
    *(s32 *)(object + 0x60) = func_00453C68(*(s32 *)(object + 0x60), (alpha << 24) | (blue_base << 16) | (green_base << 8) | red_base, 0.05f);
}
