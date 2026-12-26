/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 capacity, used, f8, fC, next; } XmlPoolBlock;
extern void *(*xml_allocate_callback)(s32);

/* Allocates a new pool block of at least the given size, rounded to 8 bytes, and returns it or
   null. */
void *xml_pool_create(u32 size)
{
  unsigned int v;
  s32 m;
  XmlPoolBlock *block;
  v = size;
  if (v < 0x20)
  {
    v = 0x20;
  }
  m = v - (v & 7);
  v = m + 8;
  block = xml_allocate_callback(m + 0x20);
  if (block == 0)
  {
    return 0;
  }
  block->next = 0;
  block->used = 0;
  block->f8 = -1;
  block->fC = -1;
  block->capacity = v;
  return block;
}
