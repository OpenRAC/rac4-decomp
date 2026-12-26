#include "common.h"
#include "names/levels.h"

/* Stores a width, turns on fitting and returns 1. */
s32 mp_list_box_set_clip_width(u8 *list, f32 width) {
    *(f32 *)(list + 0x54) = width;
    *(s32 *)(list + 0x50) = 1;
    return 1;
}
