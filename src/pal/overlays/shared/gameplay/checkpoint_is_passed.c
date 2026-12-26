/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"

#include "pal/global_00222894.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

/* Returns true when the checkpoint at the given moby index counts as passed: the index is -1,
   the slot is deleted, or it is in one of states 5 to 8. */
s32 checkpoint_is_passed(s32 index) {
    u8 state;
    void *node;

    if (index != -1) {
        goto block_2;
    }
block_1:
    return 1;
block_2:
    node = moby_array + ((u32)index << 8);
    if (node == NULL) {
        goto block_1;
    }
    state = (*(u8 *)((u8 *)(node) + (0x20)));
    if (state == 0xFE) {
        goto block_1;
    }
    if (state == 0xFD) {
        goto block_1;
    }
    if (state == 5) {
        goto block_1;
    }
    if (state == 6) {
        goto block_1;
    }
    if (state == 7) {
        goto block_1;
    }
    if (state == 8) {
        goto block_1;
    }
    return 0;
}
