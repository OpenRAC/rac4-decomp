/* cflags: -mno-split-addresses */
#include "common.h"

extern void func_0049A670(s32 index, u32 mask, s32 enable);

/* Sets or clears bits in a player's requested overlay mask through func_0049A670. */
void func_00496E78(s32 player, u32 mask, s32 enable) {
    func_0049A670(player, mask, enable);
}
