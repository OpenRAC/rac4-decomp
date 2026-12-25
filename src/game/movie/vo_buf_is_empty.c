#include "common.h"
#include "names/game.h"

/* Returns whether the video output ring holds no frames. */
s32 vo_buf_is_empty(u8 *vo_buf) {
    return *(u32 *)(vo_buf + 0xC) == 0;
}
