#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_sprite_type;
extern void gui_element_set_alignment(void *, s32, s32);

// If the object supports `gui_sprite_type` (checked with the method at +0x14 of its +8
// table), run `gui_element_set_alignment` with the two arguments and return 1; otherwise
// return 0.
s32 gui_sprite_set_alignment(void *handle, s32 x, s32 y) {
    u8 *object = handle;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(handle, gui_sprite_type) != 0) {
        gui_element_set_alignment(handle, x, y);
        return 1;
    }
    return 0;
}
