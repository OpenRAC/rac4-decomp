#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_image_type;

/* If the element is an image (type id `gui_image_type`), writes its horizontal and vertical alignment
   (bits 9-10 and 11-12 of the option word) to the two outputs and returns 1; otherwise returns
   0. */
s32 gui_image_get_alignment(void *element, s32 *out_horizontal, s32 *out_vertical) {
    u8 *object = element;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(element, gui_image_type) != 0) {
        *out_horizontal = ((u32) *(u32 *)(object + 0xC) >> 9) & 3;
        *out_vertical = ((u32) *(u32 *)(object + 0xC) >> 11) & 3;
        return 1;
    }
    return 0;
}
