#include "common.h"

extern s32 D_0021DED4, D_0021DED8;
extern s32 D_00222EE0;
s32 D_00220300 = 0;
extern void func_L00_0068A708(u64 **, s32, s32, s32, s32, s32, s32, s32);
extern void func_L00_0068A9B8(u64 **, s32, s32, s32, s32, s32, s32, s32, s32);

void func_L00_0068DF88(void)
{
  u64 *p;
  int new_var;
  s32 start;
  u32 n;
  u32 d;
  start = D_00222EE0 + 0x10;
  p = (u64 *) start;
  func_L00_0068A708(&p, D_0021DED4, D_0021DED8, D_0021DED4 >> 6, 0, 0, (D_0021DED4 + 1) << 4, (D_0021DED8 + 1) << 4);
  n = (((u32) p) - ((u32) start)) >> 4;
  ((s32 *) D_00222EE0)[0] = n | 0x10000000;
  ((s32 *) D_00222EE0)[1] = 0;
  ((s32 *) D_00222EE0)[2] = 0;
  ((s32 *) D_00222EE0)[3] = n | 0x50000000;
  new_var = 16;
  D_00222EE0 += (n * 16) + new_var;
  start = D_00222EE0 + 0x10;
  p = (u64 *) start;
  func_L00_0068A9B8(&p, D_0021DED4, D_0021DED8, D_0021DED4 >> 6, 0, 0, (D_0021DED4 + 1) << 4, (D_0021DED8 + 1) << 4, 0xFFFFFF - D_00220300);
  d = ((u32) p) - ((u32) start);
  n = d >> 4;
  ((s32 *) D_00222EE0)[0] = n | 0x10000000;
  ((s32 *) D_00222EE0)[1] = 0;
  ((s32 *) D_00222EE0)[2] = 0;
  ((s32 *) D_00222EE0)[3] = n | 0x50000000;
  D_00222EE0 += (n * new_var) + new_var;
  start = D_00222EE0 + 0x10;
  p = (u64 *) start;
  func_L00_0068A708(&p, D_0021DED4, D_0021DED8, D_0021DED4 >> 6, 0, 0, (D_0021DED4 + 1) << 4, (D_0021DED8 + 1) << 4);
  d = ((u32) p) - ((u32) start);
  n = d >> 4;
  ((s32 *) D_00222EE0)[0] = n | 0x10000000;
  ((s32 *) D_00222EE0)[1] = 0;
  ((s32 *) D_00222EE0)[2] = 0;
  ((s32 *) D_00222EE0)[3] = n | 0x50000000;
  D_00222EE0 += (n * new_var) + new_var;
}
