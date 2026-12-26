/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B2408 (NTSC-U func_003B2268, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct { u8 pad[0x14]; s32 byte_count; u8 pad2[0x28]; s32 sema; } ViBuf;
extern s32 wait_sema(s32);
extern void signal_sema(s32);
/* Rounds the pending byte count of the video input ring up to a whole 2 KB block. */
void vi_buf_flush(ViBuf *vi_buf) {
    wait_sema(vi_buf->sema);
    vi_buf->byte_count = (vi_buf->byte_count + 0x7FF) / 0x800 * 0x800;
    signal_sema(vi_buf->sema);
}
