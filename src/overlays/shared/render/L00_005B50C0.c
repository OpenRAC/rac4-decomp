/* cflags: -O2 -G8 */
#include "common.h"
#include "names/level_00.h"
extern int dma_packet_ptr;
extern u64 D_004C4BF0[];
extern u8 D_004C4C60[];
/* Appends a reference to the prepared packet at D_004C4C60 to the display list when the record's
   first byte is zero or its 64-bit value at 0x38 differs from the one at D_004C4BF0. */
void func_L00_005B50C0(unsigned int record)
{
    if (!*(u8 *)record || *(u64 *)(record + 56) != D_004C4BF0[0]) {
        *(u32 *)dma_packet_ptr = 0x30000002;
        *(u32 *)(dma_packet_ptr + 4) = (u32)D_004C4C60;
        *(u32 *)(dma_packet_ptr + 8) = 0;
        *(u32 *)(dma_packet_ptr + 12) = 0x50000002;
        dma_packet_ptr += 16;
    }
}
