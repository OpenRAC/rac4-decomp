#include "common.h"
#include "names/levels.h"

extern s32 func_0069DA50(s32, f32, f32);

/* Sets the size of every non-null line element and returns 1. */
s32 mp_text_box_set_element_size(u8 *box, f32 width, f32 height) {
    s32 i;

    for (i = 0; i < *(s32 *)(box + 0x68); i++) {
        if (((s32 *)(box + 0x6C))[i] != 0) {
            func_0069DA50(((s32 *)(box + 0x6C))[i], width, height);
        }
    }
    return 1;
}
