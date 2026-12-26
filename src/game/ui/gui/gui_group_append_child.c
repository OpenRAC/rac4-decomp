#include "common.h"
#include "names/game.h"

extern s32 gui_group_insert_at(void *, s32, s32);
// Passes its two arguments and the word at offset 0x1E8 of the first on to `gui_group_insert_at`.
s32 gui_group_append_child(void *arg0, s32 arg1) {
    return gui_group_insert_at(arg0, arg1, *(s32 *)((u8 *)arg0 + 0x1E8));
}
