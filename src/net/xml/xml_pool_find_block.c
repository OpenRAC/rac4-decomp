/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

extern void *xml_pool_create(u32);

/* Returns the first pool block with the requested free space, adding a new block to the chain
   when none has it. */
u8 *xml_pool_find_block(u8 *pool, u32 size)
{
  u8 *current = pool;
  u32 initialCapacity = *((u32 *) pool);
  u8 *next;
  u8 *created;
  for (;;)
  {
    u32 capacity = *((u32 *) current);
    u32 used = *((u32 *) (current + 4));
    if ((capacity - used) >= size)
    {
      return current;
    }
    next = *((u8 **) (current + 0x10));
    if (next == ((void *) 0))
    {
      break;
    }
    current = next;
  }

  created = xml_pool_create((size >= initialCapacity) ? (size) : (initialCapacity));
  *((u8 **) (current + 0x10)) = created;
  return created;
}
