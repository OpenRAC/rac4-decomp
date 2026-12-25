/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 size;
    s32 count;
    u8 *rd;
    u8 *wr;
} Ring;

/* Records one byte added to the ring: increments the count and advances the write pointer,
   wrapping at the end. */
void tty_queue_write_advance(Ring *ring) {
    ring->count++;
    ring->wr++;
    if (ring->wr == (u8 *)ring + (ring->size + 0x10)) {
        ring->wr = (u8 *)ring + 0x10;
    }
}
