#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_sprite_type;

// If the object supports `gui_sprite_type` (checked with the method at +0x14 of its +8
// table), store arg2 at +0x48 and arg1 at +0x4C and return 1; otherwise return 0.
s32 gui_sprite_set_sprite(void *handle, s32 arg1, s32 arg2) {
    u8 *object = handle;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(handle, gui_sprite_type) != 0) {
        *(s32 *)(object + 0x4C) = arg1;
        *(s32 *)(object + 0x48) = arg2;
        return 1;
    }
    return 0;
}
