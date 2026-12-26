#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern int dma_packet_ptr;
extern u32 snow_texture_address[];

/* Appends the DMA/GIF packet that sets up the GS state (texture, sampling, clamp, alpha blend
   and pixel test) before the falling particles are drawn. */
void snow_write_gs_state(void)
{
  s32 tag;
  s32 qword_count;
  u64 *q;
  u64 tex0;
  tag = dma_packet_ptr;
  *((s32 *) tag) = 0x10000000;
  *((s32 *) (dma_packet_ptr + 4)) = 0;
  *((s32 *) (dma_packet_ptr + 8)) = 0;
  *((s32 *) (dma_packet_ptr + 12)) = 0;
  q = (u64 *) dma_packet_ptr;
  dma_packet_ptr = (int) (q + 2);
  q[2] = 0x1000000000008006ULL;
  q[3] = 0xE;
  tex0 = ((u64) (((u32) snow_texture_address[0]) >> 8) | 0xCC004000ULL) | 0x400000000ULL;
  q[4] = tex0;
  q[5] = 6;
  q[6] = 0x6D;
  q[7] = 0x14;
  q[8] = 0;
  q[9] = 8;
  q[10] = 0x44;
  q[11] = 0x42;
  q[12] = 1;
  q[13] = 0x46;
  q[14] = 0x73001;
  q[15] = 0x47;
  dma_packet_ptr = (int) (q + 16);
  qword_count = ((dma_packet_ptr - tag) >> 4) - 1;
  *((s32 *) (tag + 0xC)) = qword_count | 0x50000000;
  *((s32 *) tag) = (*((s32 *) tag)) | qword_count;
}
