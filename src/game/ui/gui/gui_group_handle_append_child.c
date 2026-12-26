#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_group_append_child(void *, void *);

s32 gui_group_type = 0;

// If the object supports `gui_group_type` (checked with the method at +0x14 of its +8
// table), run `gui_group_append_child` with handle and arg1 and return its result;
// otherwise return 0.
s32 gui_group_handle_append_child(void *handle, void *arg1) {
    u8 *object = handle;
    u8 *table = *(u8 **)(object + 8);
    s32 (*method)(void *, s32) = *(s32 (**)(void *, s32))(table + 0x14);
    if (method(handle, gui_group_type) != 0) {
        return gui_group_append_child(handle, arg1);
    }
    return 0;
}
