#include "common.h"
#include "names/levels.h"

/* Stores a word at +0x10E90 and returns 1. */
s32 mp_list_box_set_font_mode(u32 list, u32 value) {
    *(u32*)(list + 0x10000 + 0xE90) = value;
    return 1;
}
