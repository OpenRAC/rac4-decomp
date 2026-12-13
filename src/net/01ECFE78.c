/* cflags: @ee296 -O2 -G0 */
#include "common.h"
typedef struct { char _p0[0x474]; s32 f474; } Sess;
typedef struct { Sess *f0; u32 f4; u32 f8; } Res;
extern s32 D_00167F3C[];
extern s32 func_01EA42D8(s32);
extern s32 func_01ED2458(Sess *, u32);

/* Stores a request in arg2 and sends it through the handler at 0x70 of D_00167F3C. */
s32 func_01ECFE78(Sess *s, u32 v, Res *r)
{
  s32 sp0 = 0;
  s32 c;
  u32 a1v;
  if (r == 0)
  {
    return 0x17;
  }
  r->f0 = s;
  r->f4 = v;
 do { r->f8 = 0; if (s == 0) { return 0x17; } c = func_01ED2458(s, v); a1v = v & 0xFF; if (c == 0) { return 0x17; } } while (0);
  c = func_01EA42D8(((s32 (*)(s32, u32, s32 *)) ((s32 *) D_00167F3C[0])[0x1C])(s->f474, a1v, &sp0));
  r->f8 = sp0;
  return c;
}
