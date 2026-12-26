#include "common.h"
#include "names/pal/core.h"
extern f32 func_00136378(f32 value);
f32 voice_decode_period(s32 value)
{
    return func_00136378(5.075173854827881f - (f32)value * 0.01174797024577856f);
}
