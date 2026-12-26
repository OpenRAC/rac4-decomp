#include "common.h"
#include "names/game.h"

extern s32 gui_group_get_child_count(void *object);

// Return the word at +0x40 of entry arg1 (4-byte entries from arg0) when arg1 is below the count from `gui_group_get_child_count`; otherwise return 0.
s32 gui_group_get_child(s32 arg0, s32 arg1) {
    if (arg1 < gui_group_get_child_count(arg0)) {
        return *(s32 *)(arg0 + arg1 * 4 + 0x40);
    }
    return 0;
}
