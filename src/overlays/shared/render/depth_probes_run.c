/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"


extern s32 depth_probe_pending_count;

extern char depth_probes[];

typedef struct {
    u8 pad0[0x1C];
    s32 flags;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 pad28[8];
} DepthProbeSlot;

extern u8 *dma_packet_buffers[];
extern s32 dma_packet_buffer_index;
extern void depth_buffer_read_rect(s32, s32, s32, s32, u8 *);
extern void graphics_wait_paths_idle(s32, s32);

/* Runs the pending depth probes among the 32 slots, newest slot first: reads back each probe's
   screen rectangle into one of two buffers and computes the previous one while the next
   transfers. */
void depth_probes_run(void)
{
  u8 *buffers[2];
  int clear_pending_mask;
  s32 buffer_index;
  s32 next_probe;
  s32 i;
  s32 probe_index;
  if (depth_probe_pending_count == 0)
  {
    return;
  }
  buffers[0] = dma_packet_buffers[1 - dma_packet_buffer_index];
  buffers[1] = buffers[0] + 0x40000;
  buffer_index = 0;
  next_probe = -1;
  for (i = 31; i >= 0; i--)
  {
    if (((DepthProbeSlot *) depth_probes)[i].flags & 4)
    {
      next_probe = i;
      depth_buffer_read_rect(((DepthProbeSlot *) depth_probes)[i].x, ((DepthProbeSlot *) depth_probes)[i].y, ((DepthProbeSlot *) depth_probes)[i].w, ((DepthProbeSlot *) depth_probes)[i].h, buffers[buffer_index]);
      graphics_wait_paths_idle(0, 0);
    }
  }

  if (next_probe == (-1))
  {
    return;
  }
  probe_index = next_probe;
  while (probe_index >= 0)
  {
    buffer_index = 1 - buffer_index;
    next_probe = -1;
    clear_pending_mask = ~5;
    for (i = probe_index - 1; i >= 0; i--)
    {
      if (((DepthProbeSlot *) depth_probes)[i].flags & 4)
      {
        next_probe = i;
        depth_buffer_read_rect(((DepthProbeSlot *) depth_probes)[i].x, ((DepthProbeSlot *) depth_probes)[i].y, ((DepthProbeSlot *) depth_probes)[i].w, ((DepthProbeSlot *) depth_probes)[i].h, buffers[buffer_index]);
      }
    }

    depth_probe_store_ratio(buffers[1 - buffer_index], probe_index);
    if ((((DepthProbeSlot *) depth_probes) + probe_index)->flags & 1)
    {
      (((DepthProbeSlot *) depth_probes) + probe_index)->flags &= clear_pending_mask;
      depth_probe_pending_count--;
    }
    if (next_probe >= 0)
    {
      graphics_wait_paths_idle(0, 0);
    }
    probe_index = next_probe;
  }

}
