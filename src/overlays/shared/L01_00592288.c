/* Ported from func_L01_00445C48 in OpenRAC rac3-decomp (src/levels/shared/L01_004453B8.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"

extern u8 *D_00222DE8;
extern s32 D_00222D60;
extern s16 *D_00222DE0;
extern s16 *D_0028BFE0[];
extern u8 *D_00222D14;
extern u16 D_00222DE4;
extern s32 func_L01_00592370(u8 **out, u8 *start, s32 a2, s32 a3);

s32 func_L01_00592288(u8 **out, s32 group, s32 a2, s32 a3)
{
  s16 *entry;
  u16 *new_var;
  s32 index;
  s16 **new_var2;
  s32 neg;
  if ((group < 0) || (D_00222D60 < group))
  {
    *out = 0;
    return -1;
  }
  *out = 0;
  if (1)
  {
    D_00222DE8 = 0;
  }
  new_var2 = &D_0028BFE0[group];
  entry = *new_var2;
  D_00222DE0 = entry;
  if (entry == 0)
  {
    return -1;
  }
  new_var = (u16 *) entry;
  index = (*new_var) & 0x7FFF;
  D_00222DE4 = index;
  D_00222DE8 = D_00222D14 + (index << 8);
  *out = D_00222DE8;
  neg = ((s8) D_00222DE8[32]) < 0;
  if (!a2)
  {
    if ((!a3) && (!neg))
    {
      goto found;
    }
  }
  else
    if ((!a3) || neg)
  {
    goto found;
  }
  return func_L01_00592370(out, D_00222DE8, a2, a3);
  found:
  return 0;

}
