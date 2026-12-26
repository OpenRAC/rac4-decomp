#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_group_type;
void gui_group_release_children(void *object);

// If the object supports `gui_group_type` (checked with the method at +0x14 of its +8 table), run `gui_group_release_children` on it and return 1; otherwise return 0.
s32 gui_group_clear_children(void *handle) {
    if ((*(s32 (**)(void *, s32))(*(u8 **)((u8 *)handle + 8) + 0x14))(handle, gui_group_type) != 0) {
        gui_group_release_children(handle);
        return 1;
    }
    return 0;
}
