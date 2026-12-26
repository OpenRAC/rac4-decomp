#include "common.h"
#include "names/levels.h"

/* Stores the row color and returns 1. */
s32 mp_text_row_set_color(void *row, s32 color) {
    *(s32*)((u8*)row + 0x130) = color; return 0x1;
}
