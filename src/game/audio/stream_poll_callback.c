/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_003A2E90 (NTSC-U func_003A2D50, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

/* Sound driver callback for a channel waiting on a reply (handle -1): restores the handle, and
   sets state 7 if it is 0. */
void stream_poll_callback(s32 handle, long user) {
    u8 *channel = (u8 *)(s32)user;
    if (channel == 0) return;
    if (*(u32 *)channel == 0xFFFFFFFF) {
        *(s32 *)channel = handle;
        if (handle == 0) *(s16 *)(channel + 0xA) = 7;
    }
}
