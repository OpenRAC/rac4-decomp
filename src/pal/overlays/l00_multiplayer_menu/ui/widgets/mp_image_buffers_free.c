/* cflags: @ee296 -O2 -G8 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 D_L00_00220CE8;
extern s32 D_L00_00220CEC[];
extern s32 D_L00_00220CF8;

extern void packet_wait_flags(u32 mask);
extern void packet_buffer_set_level_size(void);
extern void dma_buffer_reset(void);

/* Clears the two image buffer pointers and the load address, waits for the packet, then
   reinitializes the video buffers. */
void mp_image_buffers_free(void)
{
    D_L00_00220CE8 = 0;
    D_L00_00220CEC[0] = 0;
    D_L00_00220CF8 = 0;

    packet_wait_flags(1);
    packet_buffer_set_level_size();
    dma_buffer_reset();
}
