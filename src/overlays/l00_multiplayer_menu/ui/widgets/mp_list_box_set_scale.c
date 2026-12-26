#include "common.h"
#include "names/levels.h"

/* Stores two floats at +0x10A68 and +0x10A6C and returns 0. */
s32 mp_list_box_set_scale(u32 list, f32 x_scale, f32 y_scale) {
    *(f32*)(list + 0x10000 + 0xA68) = x_scale;
    *(f32*)(list + 0x10000 + 0xA6C) = y_scale;
    return 0;
}
