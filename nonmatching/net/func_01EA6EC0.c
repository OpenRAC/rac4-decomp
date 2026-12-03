/* Not matching yet: BYTES 12/272 (tools/try_func.py func_01EA6EC0 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_01EA7248(s32 *arg0, s32 *arg1);

typedef struct Type1 Type1;
struct Type1
{
  s32 f0;
  u32 f4;
  u32 f8;
  u32 fC;
  u32 f10;
};

s32 func_01EA6EC0(Type1 *arg0, u8 *arg1, u32 arg2)
{
  s32 result = 2;
  u32 sp0 = 0;
  u32 s1;

  if (arg0 != 0 && arg1 != 0 && arg2 != 0)
  {
    s32 r = func_01EA7248((s32 *)arg0, &sp0);
    if (r != 0)
    {
      return r;
    }
    if (sp0 < arg2)
    {
      return 0xC8;
    }
    s1 = arg0->f8 - arg0->f4;
    if (s1 >= arg2)
    {
      func_0011A370((u8 *)(arg0->f10 + arg0->f4), arg1, arg2);
      arg0->fC += arg2;
      arg0->f4 += arg2;
      if (arg0->f4 == arg0->f8)
      {
        arg0->f4 = 0;
      }
    }
    else
    {
      arg2 -= s1;
      func_0011A370((u8 *)(arg0->f10 + arg0->f4), arg1, s1);
      arg0->fC += s1;
      func_0011A370((u8 *)arg0->f10, arg1 + s1, arg2);
      arg0->fC += arg2;
      arg0->f4 = arg2;
    }
    result = 0;
  }
  return result;
}
