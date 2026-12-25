#include "common.h"

/* Stores two floats at +0x10A68 and +0x10A6C and returns 0. */
s32 func_L00_00713690(u32 list, f32 x_scale, f32 y_scale) {
    *(f32*)(list + 0x10000 + 0xA68) = x_scale;
    *(f32*)(list + 0x10000 + 0xA6C) = y_scale;
    return 0;
}
