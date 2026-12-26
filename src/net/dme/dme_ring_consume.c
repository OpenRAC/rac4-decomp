/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern s32 dme_ring_normalize(void *arg0, s32 arg1);
extern s32 dme_ring_used_bytes(void *object, s32 *out);

/* Advances the ring's read cursor by length bytes, wrapping at the end, then normalizes the ring.
   Returns 0, 2 without a ring or 0xC8 when fewer bytes are stored. */
s32 dme_ring_consume(void *ring, u32 length)
{
  u32 *words;
  u32 used;
  u32 capacity;
  u32 read_index;
  u32 tail;
  s32 result;
  words = ring;
  result = 2;
  used = 0;
  if (ring == 0)
  {
    goto out;
  }
  if (length != 0)
  {
    result = dme_ring_used_bytes(ring, (s32 *) (&used));
    if (result != 0)
    {
      goto out;
    }
    if (used >= length)
    {
      capacity = words[2];
      read_index = words[0];
      tail = capacity - read_index;
 do { if (!(length >= tail)) { words[0] = read_index + length; } else { words[0] = length - tail; } words[3] -= length; } while (0);
      result = dme_ring_normalize(ring, 0);
      if (result != 0)
      {
        goto out;
      }
      goto done;
    }
    result = 0xC8;
    goto out;
  }
  done:
  result = 0;

  out:
  return result;

}
