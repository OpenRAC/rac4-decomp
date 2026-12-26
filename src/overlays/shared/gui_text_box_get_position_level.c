#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 gui_text_box_type_level;

// If the object supports `gui_text_box_type_level` (checked with the method at +0x14 of its +8
// table), copy the two floats at +0x14 and +0x18 to the out pointers and return
// 1; otherwise return 0.
s32 gui_text_box_get_position_level(void *arg0, f32 *out_a, f32 *out_b) {
    u8 *object = arg0;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(arg0, gui_text_box_type_level) != 0) {
        *out_a = *(f32 *)(object + 0x14);
        *out_b = *(f32 *)(object + 0x18);
        return 1;
    }
    return 0;
}
