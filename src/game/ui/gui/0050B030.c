#include "common.h"

extern s32 D_00220B6C;

/* If the element is of this type (type id D_00220B6C), writes its horizontal and vertical
   alignment (bits 9-10 and 11-12 of the option word) to the two outputs and returns 1; otherwise
   returns 0. */
s32 func_0050B030(void *element, s32 *out_horizontal, s32 *out_vertical) {
    u8 *object = element;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(element, D_00220B6C) != 0) {
        *out_horizontal = (*(u32 *)(object + 0xC) >> 9) & 3;
        *out_vertical = (*(u32 *)(object + 0xC) >> 11) & 3;
        return 1;
    }
    return 0;
}
