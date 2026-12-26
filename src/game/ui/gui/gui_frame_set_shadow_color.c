#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_frame_type;

// If the object's method at +0x14 of its +8 table accepts `gui_frame_type`, store the value at +0x34 and return 1; otherwise return 0.
s32 gui_frame_set_shadow_color(void *handle, s32 value) {
    u8 *object = handle;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(handle, gui_frame_type) != 0) {
        *(s32 *)(object + 0x34) = value;
        return 1;
    }
    return 0;
}
