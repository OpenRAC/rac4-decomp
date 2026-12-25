/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x1C];
    f32 f1C;
    char _p20[0x8];
    f32 f28;
    char _p2C[0x94];
    s32 fC0;
    char _pC4[0x10];
    char *fD4;
    char _pD8[0x20];
    f32 fF8;
};

extern void assert_fail(char *arg0, s32 arg1);
extern s32 D_0019DC20[];

/* Accumulates entry offsets and checks the running sum. */
void func_01F020DC(Type1 *arg0)
{
  s32 i;
  f32 sum;
  i = 0;
  arg0->f28 = arg0->fF8;
  sum = arg0->f1C + arg0->fF8;
  if (arg0->fC0 > 0)
  {
    do
    {
      ((f32 *)arg0->fD4)[i * 4 + 1] = sum;
      arg0->f28 = arg0->f28 + ((f32 *)arg0->fD4)[i * 4];
      sum += ((f32 *)arg0->fD4)[i * 4];
      i++;
      if (sum != (arg0->f28 + arg0->f1C))
      {
        assert_fail((char *) D_0019DC20, 0x423);
      }
    }
    while (i < arg0->fC0);
  }
}
