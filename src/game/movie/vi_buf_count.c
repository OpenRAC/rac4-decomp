/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B23B8 (NTSC-U func_003B2218, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void wait_sema(s32);
extern void signal_sema(s32);
/* Returns the number of bytes queued in the video input ring. */
s32 vi_buf_count(u8 *vi_buf) {
    s32 bytes;
    wait_sema(*(s32 *)(vi_buf + 0x40));
    bytes = (*(s32 *)(vi_buf + 0x10) << 11) + *(s32 *)(vi_buf + 0x14);
    signal_sema(*(s32 *)(vi_buf + 0x40));
    return bytes;
}
