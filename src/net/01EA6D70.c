/* cflags: @ee296 -O2 -G0 */
#include "common.h"
extern s32 func_01EA70B0(void *arg0, s32 arg1);
extern s32 func_01EA71C8(void *object, s32 *out);

s32 func_01EA6D70(void *obj, u32 len)
{
  u32 *w;
  u32 avail;
  u32 end;
  u32 cur;
  u32 room;
  s32 result;
  w = obj;
  result = 2;
  avail = 0;
  if (obj == 0)
  {
    goto out;
  }
  if (len != 0)
  {
    result = func_01EA71C8(obj, (s32 *) (&avail));
    if (result != 0)
    {
      goto out;
    }
    if (avail >= len)
    {
      end = w[2];
      cur = w[0];
      room = end - cur;
 do { if (!(len >= room)) { w[0] = cur + len; } else { w[0] = len - room; } w[3] -= len; } while (0);
      result = func_01EA70B0(obj, 0);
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
