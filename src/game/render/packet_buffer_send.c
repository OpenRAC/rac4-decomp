#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

/* packet busy flags: the DMA interrupt handler clears them */
volatile s32 packet_pending_flags = 0; /* volatile: the DMA interrupt handler */
extern s32 packet_buffer_peak_used_size;
extern s32 packet_buffer_last_used_size;
extern s32 packet_buffer_size;
extern s32 packet_buffer_index;
extern s32 packet_buffers[];
extern u32 *display_list_cursor;
extern s32 *sce_dma_get_chan(s32);
extern void sce_dma_send(s32 *, s32);
extern void flush_cache(s32);
extern void view_instance_lists_reset(void);
extern void packet_buffer_swap(void);
extern void packet_wait_flags(s32);

/* Close the current packet buffer with an end tag and send it as a DMA chain on channel 1; wait and swap if it overflowed. */
void packet_buffer_send(void) {
    s32 used;
    s32 flags;
    s32 overflowed;
    s32 peak_used;
    s32 *channel;
    used = (s32)display_list_cursor - packet_buffers[packet_buffer_index];
    flags = packet_pending_flags | 0x1F;
    peak_used = packet_buffer_peak_used_size;
    if (peak_used < used) peak_used = used;
    packet_pending_flags = flags;
    overflowed = packet_buffer_size < used;
    packet_buffer_last_used_size = used;
    packet_buffer_peak_used_size = peak_used;
    if (0 == overflowed || packet_buffer_index == 0) {
        display_list_cursor[0] = 0x70000000;
        display_list_cursor[1] = 0;
        display_list_cursor[2] = 0;
        display_list_cursor[3] = 0;
        channel = sce_dma_get_chan(1);
        *channel |= 0xC0;
        flush_cache(0);
        sce_dma_send(channel, packet_buffers[packet_buffer_index]);
        if (overflowed != 0) {
            packet_wait_flags(1);
            packet_buffer_swap();
        }
    } else {
        packet_pending_flags = 0;
        view_instance_lists_reset();
    }
}
