/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
extern u8 *func_00490968(s32);
extern void func_00491920();

u8 *func_00491AC0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) STACK_ARGS;

/* Allocates a particle of type 2 and sets it up to blend from one velocity and color to another
   while fading in and out. Returns it, or 0. */
u8 *func_00491AC0(s32 position, s32 start_velocity, s32 end_velocity, s32 start_color, s32 end_color, s32 fade_in, s32 blend, s32 fade_out, s32 texture)
{
    u8 *particle;

    particle = func_00490968(2);
    if (particle != 0) {
        func_00491920(particle, position, start_velocity, end_velocity, start_color, end_color, fade_in, blend, fade_out, texture);
    }
    return particle;
}
