#include "common.h"
#include "names/levels.h"

/* Stores the image index and returns 1. */
s32 mp_sprite_widget_set_image(void *widget, s32 image) {
    *(s32*)((u8*)widget + 0x60) = image; return 0x1;
}
