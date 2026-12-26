#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_element_type;

// If the object supports `gui_element_type` (checked with the method at +0x14 of its +8
// table), copy the two floats at +0x14 and +0x18 to the out pointers and return
// 1; otherwise return 0.
s32 gui_base_get_position(void *arg0, f32 *out_a, f32 *out_b) {
    u8 *object = arg0;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(arg0, gui_element_type) != 0) {
        *out_a = *(f32 *)(object + 0x14);
        *out_b = *(f32 *)(object + 0x18);
        return 1;
    }
    return 0;
}
