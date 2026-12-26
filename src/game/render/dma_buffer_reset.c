#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 memory_layout_short[];
extern s32 packet_buffers_short[];
extern s32 display_list_cursor_short;
extern s32 packet_buffer_index_short;
extern s32 D_221E3C;
extern void packet_buffer_update_limits(void);
/* Points the DMA list back at the start of its buffer and recomputes the buffer limits. */
void dma_buffer_reset(void)
{
  unsigned int start;
  start = memory_layout_short[3];
  packet_buffers_short[1] = memory_layout_short[4];
  packet_buffers_short[0] = start;
  display_list_cursor_short = memory_layout_short[3];
  packet_buffer_index_short = 0;
  packet_buffer_update_limits();
  D_221E3C = 0;
}
