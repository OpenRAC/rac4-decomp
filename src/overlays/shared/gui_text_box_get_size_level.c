#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* If the object supports `gui_text_box_type_level` (checked with the method at +0x14 of its +8 table), store the float at +0x1C into *out_1c and the float at +0x20 into *out_20 and return 1; otherwise return 0. */
extern s32 gui_text_box_type_level;
s32 gui_text_box_get_size_level(void *arg0, f32 *out_1c, f32 *out_20) {
    u8 *object = arg0;
    u8 *vtable = *(u8 **)(object + 8);
    s32 (*is_type)(void *, s32) = *(s32 (**)(void *, s32))(vtable + 0x14);
    if (is_type(arg0, gui_text_box_type_level) != 0) {
        *out_1c = *(f32 *)(object + 0x1C);
        *out_20 = *(f32 *)(object + 0x20);
        return 1;
    }
    return 0;
}
