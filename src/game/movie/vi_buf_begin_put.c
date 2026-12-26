/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B1C10 (NTSC-U func_003B1A70, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void signal_sema(s32);
extern void wait_sema(s32);
/* Gives the writable space of the video input ring as up to two spans, the second one used when
   the space wraps around. */
void vi_buf_begin_put(vi_buf, first, first_size, second, second_size)
    void *vi_buf;
    s32 *first;
    s32 *first_size;
    s32 *second;
    s32 *second_size;
{
  s32 var1;
  s32 size;
  s32 dma_start;
  s32 pending;
  s32 free_bytes;
  s32 var6;
  s32 write_offset;
  wait_sema(*((s32 *) (((u8 *) vi_buf) + 0x40)));
  dma_start = *((s32 *) (((u8 *) vi_buf) + 0x10));
  pending = *((s32 *) (((u8 *) vi_buf) + 0x14));
  var6 = dma_start + 2;
  size = *((s32 *) (((u8 *) vi_buf) + 0x18));
  write_offset = ((s32) ((((*((s32 *) (((u8 *) vi_buf) + 0xC))) + dma_start) << 0xB) + pending)) % size;
  free_bytes = (((*((s32 *) (((u8 *) vi_buf) + 8))) - var6) << 0xB) - pending;
  ;
  if ((size - write_offset) >= free_bytes)
  {
    *first = (*((s32 *) (((u8 *) vi_buf) + 0))) + write_offset;
    *first_size = free_bytes;
    *second = 0;
    *second_size = 0;
  }
  else
  {
    *first = (*((s32 *) (((u8 *) vi_buf) + 0))) + write_offset;
    *first_size = (*((s32 *) (((u8 *) vi_buf) + 0x18))) - write_offset;
    *second = *((s32 *) (vi_buf + 0));
    *second_size = free_bytes - ((*((s32 *) (((u8 *) vi_buf) + 0x18))) - write_offset);
  }
  dma_start = var6;
  ((void (*)(s32, s32, s32, s32)) signal_sema)(*((s32 *) (((u8 *) vi_buf) + 0x40)), free_bytes, dma_start, write_offset);
}
