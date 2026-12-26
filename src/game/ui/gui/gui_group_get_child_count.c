#include "common.h"
#include "names/game.h"

// Return the word at +0x1E8.
s32 gui_group_get_child_count(void *object) {
    return *(s32 *)((u8 *)object + 0x1E8);
}
