/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/level_00.h"


extern s32 depth_probe_pending_count;

extern char D_0023C030[];

typedef struct {
    u8 pad0[0x1C];
    s32 flags;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 pad28[8];
} DepthProbeSlot;

extern u8 *D_00222ED8[];
extern s32 D_00222EEC;
extern void func_L00_005C5428(s32, s32, s32, s32, u8 *);
extern void func_00131A08(s32, s32);

/* Runs the pending depth probes among the 32 slots, newest slot first: reads back each probe's
   screen rectangle into one of two buffers and computes the previous one while the next
   transfers. */
void func_L00_005B2BD0(void)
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
  buffers[0] = D_00222ED8[1 - D_00222EEC];
  buffers[1] = buffers[0] + 0x40000;
  buffer_index = 0;
  next_probe = -1;
  for (i = 31; i >= 0; i--)
  {
    if (((DepthProbeSlot *) D_0023C030)[i].flags & 4)
    {
      next_probe = i;
      func_L00_005C5428(((DepthProbeSlot *) D_0023C030)[i].x, ((DepthProbeSlot *) D_0023C030)[i].y, ((DepthProbeSlot *) D_0023C030)[i].w, ((DepthProbeSlot *) D_0023C030)[i].h, buffers[buffer_index]);
      func_00131A08(0, 0);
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
      if (((DepthProbeSlot *) D_0023C030)[i].flags & 4)
      {
        next_probe = i;
        func_L00_005C5428(((DepthProbeSlot *) D_0023C030)[i].x, ((DepthProbeSlot *) D_0023C030)[i].y, ((DepthProbeSlot *) D_0023C030)[i].w, ((DepthProbeSlot *) D_0023C030)[i].h, buffers[buffer_index]);
      }
    }

    func_L00_005B2B30(buffers[1 - buffer_index], probe_index);
    if ((((DepthProbeSlot *) D_0023C030) + probe_index)->flags & 1)
    {
      (((DepthProbeSlot *) D_0023C030) + probe_index)->flags &= clear_pending_mask;
      depth_probe_pending_count--;
    }
    if (next_probe >= 0)
    {
      func_00131A08(0, 0);
    }
    probe_index = next_probe;
  }

}
