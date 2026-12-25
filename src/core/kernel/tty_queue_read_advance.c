/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 size;
    s32 count;
    u8 *rd;
    u8 *wr;
} Ring;

/* Records one byte taken from the ring: decrements the count and advances the read pointer,
   wrapping at the end. */
void tty_queue_read_advance(Ring *ring) {
    ring->count--;
    ring->rd++;
    if (ring->rd == (u8 *)ring + (ring->size + 0x10)) {
        ring->rd = (u8 *)ring + 0x10;
    }
}
