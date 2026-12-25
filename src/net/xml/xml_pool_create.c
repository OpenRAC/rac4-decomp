/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0, f4, f8, fC, f10; } Blk;
extern void *(*D_0016AC68)(s32);

/* Allocates a new pool block of at least the given size, rounded to 8 bytes, and returns it or
   null. */
void *xml_pool_create(u32 size)
{
  unsigned int v;
  s32 m;
  Blk *block;
  v = size;
  if (v < 0x20)
  {
    v = 0x20;
  }
  m = v - (v & 7);
  v = m + 8;
  block = D_0016AC68(m + 0x20);
  if (block == 0)
  {
    return 0;
  }
  block->f10 = 0;
  block->f4 = 0;
  block->f8 = -1;
  block->fC = -1;
  block->f0 = v;
  return block;
}
