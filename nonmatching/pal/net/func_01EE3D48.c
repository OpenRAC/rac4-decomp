/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss.
 * BYTES 5/104 (4 words differ). Clamps and aligns the allocation size and initializes the header. The
 * allocator address setup and clamp use different registers and scheduling.
 * PAL main binds D_0016AC68 to 0016ACE8. The address setup moved, so the position-based audit cannot compare
 * its relocation.
 * Reproduce: python3 tools/check_func.py --version pal func_01EE3D48 nonmatching/pal/net/func_01EE3D48.c
 * --diff
 */
#include "common.h"

typedef struct { s32 f0, f4, f8, fC, f10; } Blk;
extern Blk *(*D_0016AC68)(s32);

void *func_01EE3D48(u32 n)
{
  unsigned int v;
  s32 m;
  Blk *p;
  v = n;
  if (v < 0x20)
  {
    v = 0x20;
  }
  m = v - (v & 7);
  v = m + 8;
  p = D_0016AC68(m + 0x20);
  if (p == 0)
  {
    return 0;
  }
  p->f10 = 0;
  p->f4 = 0;
  p->f8 = -1;
  p->fC = -1;
  p->f0 = v;
  return p;
}
