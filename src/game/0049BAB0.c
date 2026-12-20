/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
} Entry34; /* 0x34 */

extern Entry34 D_00306F2C[];
extern Entry34 D_003070D8[];
extern u8 D_00306F28[];

extern s32 func_00505B20(void);
extern void func_00505AD8(s32);
extern void func_00504F68(s32, s32);
extern void func_00504238(s32, f32, f32);
extern void func_005058E0(s32, f32, f32);
extern void func_00505328(s32, u32);
extern u32 func_00498918(s32, s32);
extern void func_005056C8(s32, u32, u32, u32, u32);

void func_0049BAB0(s32 arg0, s32 arg1)
{
  Entry34 *s5;
  s32 fp;
  u32 *new_var;
  s32 s4;
  s32 s0;
  u32 c0;
  u32 c1;
  u32 c2;
  f32 f24;
  f32 f25;
  f32 f26;
  f32 f27;
  f32 f22;
  f32 f23;
  f32 f20;
  f32 f21;
  f32 f7;
  if (arg0 == 4)
  {
    s5 = &D_00306F2C[arg1];
  }
  else
  {
    s5 = (Entry34 *) ((((u8 *) D_003070D8) + (arg0 << 9)) + (arg1 * 0x34));
  }
  fp = func_00505B20();
  func_00505AD8((D_00306F28[0]) ? (4) : (arg0));
  s4 = (0x100001 + (arg0 << 6)) + (arg1 << 3);
  func_00504F68(s4 + 1, s5->f28 > 0.0f);
  if (s5->f28 > 0.0f)
  {
    f32 f0 = s5->f0;
    f32 dz = s5->fC * f0;
    f32 dw;
    f32 dx;
    f32 dy;
    f7 = (1.0f - s5->f28) * 0.1f;
    dw = s5->f10 * f0;
    dx = s5->f4 * f0;
    dy = s5->f8 * f0;
    f24 = (s5->f1C + dz) + f7;
    f25 = (s5->f20 + dw) + (f7 * 1.33333f);
    f26 = s5->f14 + dx;
    f27 = s5->f18 + dy;
    if (s5->f30 > 0.0f)
    {
      u32 col;
      f32 f1 = s5->f30 * 0.0f;
      f24 += f1;
      f25 += f1 * 1.33333f;
      col = (s32) ((s5->f28 * s5->f30) * 128.0f);
      new_var = &col;
      col = (col << 24) | 0xD0D0D0;
      func_00504F68(s4 + 3, 1);
      func_00504238(s4 + 3, f26, f27);
      func_005058E0(s4 + 3, f24 + 0.008f, f25 + 0.008f);
      func_00505328(s4 + 3, col);
      f22 = 0.01f - ((1.0f - s5->f30) * 0.1f);
      f23 = f22 * 1.33333f;
      col = (s32) ((s5->f28 * s5->f30) * 128.0f);
      col = (col << 24) | 0xD0D0D0;
      func_00504F68(s4 + 4, 1);
      f20 = f24 * 0.5f;
      f21 = f25 * 0.5f;
      func_00504238(s4 + 4, (f26 - f20) + f22, (f27 - f21) + f23);
      func_00505328(s4 + 4, *new_var);
      func_00504F68(s4 + 5, 1);
      func_00504238(s4 + 5, (f26 + f20) - f22, (f27 + f21) - f23);
      func_00505328(s4 + 5, col);
    }
    else
    {
      func_00504F68(s4 + 3, 0);
      func_00504F68(s4 + 4, 0);
      func_00504F68(s4 + 5, 0);
    }
    c0 = func_00498918(1, 0);
    c0 = (((s32) (((f32) (c0 >> 24)) * (s5->f28 * 0.75f))) << 24) | (c0 & 0xFFFFFF);
    c1 = func_00498918(1, 1);
    c1 = (((s32) (((f32) (c1 >> 24)) * (s5->f28 * 0.75f))) << 24) | (c1 & 0xFFFFFF);
    c2 = func_00498918(1, 2);
    c2 = (((s32) (((f32) (c2 >> 24)) * (s5->f28 * 0.75f))) << 24) | (c2 & 0xFFFFFF);
    s0 = ((0x100001 + (arg0 << 6)) + (arg1 << 3)) + 2;
    func_00504238(s0, f26, f27);
    func_005058E0(s0, f24, f25);
    func_00505328(s0, c0);
    func_005056C8(s0, c2, c0, c0, c1);
  }
  func_00505AD8(fp);
}
