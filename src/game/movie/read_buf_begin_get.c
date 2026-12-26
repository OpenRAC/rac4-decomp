/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B1750 (NTSC-U func_003B15B0, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

typedef struct { s32 put, count, size; } ReadBufRing;
/* Returns the number of buffered bytes of the movie read buffer and, when there are any, points
   out at the oldest of them in the ring. */
s32 read_buf_begin_get(u8 *read_buf, u8 **data) {
    ReadBufRing *ring = (ReadBufRing *)(read_buf + 0x50000);
    if (ring->count != 0) *data = read_buf + (ring->put - ring->count + ring->size) % ring->size;
    return ring->count;
}
