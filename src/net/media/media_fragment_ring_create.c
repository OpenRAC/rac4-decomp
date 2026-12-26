/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern void dme_heap_calloc(void *, s32);

/* Allocates a block through `dme_heap_calloc` and zeroes its header words and 64 records of 512 bytes; returns the block or NULL. */
void *media_fragment_ring_create(void) {
    void *blk;
    u32 i;

    blk = NULL;
    dme_heap_calloc(&blk, 0x800C);
    if (blk != NULL) {
        *(s32 *)blk = 0;
        *(s32 *)((u8 *)blk + 4) = 0;
        *(s32 *)((u8 *)blk + 8) = 0;
        i = 0;
        do {
            *(s32 *)((u8 *)blk + (i << 9) + 0xC) = 0;
            *(s32 *)((u8 *)blk + (i << 9) + 0x10) = 0;
            i++;
        } while (i < 0x40);
    }
    return blk;
}
