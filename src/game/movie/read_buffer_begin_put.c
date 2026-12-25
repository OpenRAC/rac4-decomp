/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_003B16E0 (NTSC-U func_003B1540, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

/* Returns the free space in the read buffer and, when there is some, the address to write at. */
s32 read_buffer_begin_put(u8 *buffer, void **write_pointer) {
    u8 *q = buffer + 0x50000;
    s32 free_bytes = *(s32 *)(q + 8) - *(s32 *)(q + 4);
    if (free_bytes != 0) {
        *write_pointer = buffer + *(s32 *)q;
    }
    return free_bytes;
}
