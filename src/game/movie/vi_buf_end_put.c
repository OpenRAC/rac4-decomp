/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B1D00 (NTSC-U func_003B1B60, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct { u8 pad[0x14]; s32 byte_count; u8 pad2[0x28]; s32 sema; u8 pad3[4]; unsigned long total_bytes; } ViBuf;
extern s32 wait_sema(s32);
extern void signal_sema(s32);
/* Records that byte_count bytes were written into the video input ring. */
void vi_buf_end_put(vi_buf, byte_count)
ViBuf *vi_buf;
s32 byte_count;
{
    wait_sema(vi_buf->sema);
    vi_buf->byte_count += byte_count;
    vi_buf->total_bytes = byte_count + vi_buf->total_bytes;
    signal_sema(vi_buf->sema);
}
