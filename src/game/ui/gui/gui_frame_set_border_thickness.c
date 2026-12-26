#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_frame_type;

// If the object supports `gui_frame_type` (checked with the method at +0x14 of its +8
// table), store the two floats at +0x40 and +0x44 and return 1; otherwise
// return 0.
s32 gui_frame_set_border_thickness(void *handle, f32 x, f32 y) {
    u8 *object = handle;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32, f32, f32) = *(s32 (**)(void *, s32, f32, f32))(table + 0x14);
    if (method(handle, gui_frame_type, x, y) != 0) {
        *(f32 *)(object + 0x40) = x;
        *(f32 *)(object + 0x44) = y;
        return 1;
    }
    return 0;
}
