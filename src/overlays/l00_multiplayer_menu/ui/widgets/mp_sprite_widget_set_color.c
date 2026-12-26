#include "common.h"
#include "names/levels.h"

/* Stores the color and returns 1. */
s32 mp_sprite_widget_set_color(void *widget, s32 color) {
    *(s32*)((u8*)widget + 0x74) = color; return 0x1;
}
