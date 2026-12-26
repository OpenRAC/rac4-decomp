#include "common.h"
#include "names/game.h"

/* Returns nonzero when the words at offsets 0xC and 0x10 are equal. */
s32 vo_buf_is_full(s32 *arg0) {
    return arg0[3] == arg0[4];
}
