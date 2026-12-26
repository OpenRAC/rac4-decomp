#include "ui_object.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_text_box_type;

// If the object supports `gui_text_box_type` (checked with the method at +0x14 of its +8
// table), set or clear the bits of mask in the +0xC flags according to enable
// and return 1; otherwise return 0.
s32 gui_text_box_set_flags(void *handle, u32 mask, u32 enable) {
    u8 *object = handle;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(handle, gui_text_box_type) != 0) {
        if (enable != 0) {
            *(u32 *)(object + 0xC) |= mask;
        } else {
            *(u32 *)(object + 0xC) &= ~mask;
        }
        return 1;
    }
    return 0;
}
