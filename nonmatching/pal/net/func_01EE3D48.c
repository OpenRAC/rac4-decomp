/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 5/104 (4 words differ).
 *
 * The previous PAL draft has the same byte verdict. This draft computes the padding with
 * unsigned addition and uses the sized allocator contract.
 *
 * Best candidate p3.c, BYTES 5/104 across four words. The unsigned padded-size arithmetic
 * preserved the existing near verdict. Only the allocator address loads and clamp register
 * differ, at +0x04, +0x14, +0x18 and +0x1C. Introducing an allocator local, updating the size
 * parameter in place, or using the existing callback-array spelling gave 100-byte forms. The
 * archive has already exhausted clamp ordering and whole-file scheduling/profile alternatives.
 * A stock profile or expression yielding the retail split address and clamp schedule would
 * unblock this. Main PAL reference is D_0016AC68 at 0016ACE8, confirmed independently by the
 * setter at 01EE4DD8. The callback takes a sized request and returns writable storage or NULL.
 * A shared declaration across the setter, allocator callers and array spelling would be needed
 * for landing, along with a caller bound on the padded allocation request. No relocation audit
 * was run because there was no raw MATCH.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EE3D48__pal nonmatching/pal/net/func_01EE3D48.c --diff
 */
#include "common.h"

typedef struct { s32 f0, f4, f8, fC, f10; } Blk;
extern void *(*D_0016AC68)(s32);

void *func_01EE3D48__pal(u32 n)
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
  v = (u32)m + 8U;
  p = D_0016AC68((u32)m + 0x20U);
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
