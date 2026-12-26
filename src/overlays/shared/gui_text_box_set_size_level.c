#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 gui_text_box_type_level;

// If the object supports `gui_text_box_type_level` (checked with the method at +0x14 of its +8
// table), store the two floats at +0x1C and +0x20 and return 1; otherwise
// return 0.
s32 gui_text_box_set_size_level(void *arg0, f32 fparg0, f32 fparg1) {
    u8 *object = arg0;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32, f32, f32) = *(s32 (**)(void *, s32, f32, f32))(table + 0x14);
    if (method(arg0, gui_text_box_type_level, fparg0, fparg1) != 0) {
        *(f32 *)(object + 0x1C) = fparg0;
        *(f32 *)(object + 0x20) = fparg1;
        return 1;
    }
    return 0;
}
