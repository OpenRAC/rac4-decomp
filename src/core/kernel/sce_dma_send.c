/* cflags: @ee29 */
#include "common.h"
#include "names/core.h"
extern u32 dma_scratchpad_address(u32);
extern void dma_wait_channel(void *);

/* Starts a chain mode DMA transfer on a channel from the given tag address. */
void sce_dma_send(u8 *channel, u32 tag_address)
{
    u32 value = dma_scratchpad_address(tag_address);
    s32 flags;
    dma_wait_channel((void *)channel);
    if (*(u32 *)(channel + 0x30) != 0xFFFFFFFFU)
        *(u32 *)(channel + 0x30) = value;
    flags = *(s32 *)channel;
    *(u32 *)(channel + 0x20) = 0;
    *(s32 *)channel = (flags & ~0xC) | 0x105;
}
