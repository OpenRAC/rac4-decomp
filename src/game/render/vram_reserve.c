/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_003D6DD8 (NTSC-U func_003D6C70, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

/* Rounds the address up to the next multiple of 0x2000 and advances it past size bytes. */
s32 vram_reserve(s32 *address, s32 size)
{
    s32 start = *address;
    start = (start + 0x1FFF) & -0x2000;
    *address = start + size;
    return start;
}
