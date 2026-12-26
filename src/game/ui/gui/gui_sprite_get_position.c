#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_sprite_type;

// If the object supports `gui_sprite_type` (checked with the method at +0x14 of its +8
// table), copy the two floats at +0x14 and +0x18 to the out pointers and return
// 1; otherwise return 0.
s32 gui_sprite_get_position(void *handle, f32 *x, f32 *y) {
    u8 *object = handle;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(handle, gui_sprite_type) != 0) {
        *x = *(f32 *)(object + 0x14);
        *y = *(f32 *)(object + 0x18);
        return 1;
    }
    return 0;
}
