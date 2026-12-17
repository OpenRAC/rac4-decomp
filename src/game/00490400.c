#include "common.h"

extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern void *D_0021DDCC;
extern u8 D_0021DA60;
extern u8 D_21DA60;
extern u8 D_003D8C90[];

extern s32 func_0013BA98(s32, s32);
extern void func_0048FB70(void *, void *, s32);
extern s32 func_0013BD50(s32, s32, s32, s32);
extern s32 func_0013BE88(s32, s32, s32, s32);
extern s32 func_0013BBD0(s32, s32);
extern s32 func_0013BC30(s32, s32, s32, s32);
extern s32 func_0013C008(s32, s32, u8 *);
extern s32 func_0013C190(s32, s32);
extern s32 func_0013C210(s32, s32);
extern u8 func_0013B0F8(s32);
extern s32 func_0013BA20(s32, s32, void *);
extern void func_0013BF40(s32, s32, void *);

void func_00490400(u8 *s0)
{
  s32 v1;
  s32 s2;
  s32 s3;
  s32 v0;
  s32 i;
  s32 s1;
  *((s32 *) (s0 + 0x1A0)) = 0;
  v1 = *((s32 *) (s0 + 0x1B0));
  s2 = s0[0x54C];
  s3 = s0[0x558];
  *((s32 *) (s0 + 0x1AC)) = *((s32 *) (s0 + 0x348));
  *((s32 *) (s0 + 0x1B0)) = 0;
  *((s32 *) (s0 + 0x1BC)) = v1;
  *((s32 *) (s0 + 0x19C)) = func_0013BA98(s2, s3);
  if ((*((s32 *) (s0 + 0x19C))) == 0)
  {
    *((s32 *) (s0 + 0x198)) = 0;
    s0[0x551] = 1;
  }
  if (((D_0021EDD4 == 0) && (D_0021EDD8 == 0)) && (s0 == D_0021DDCC))
  {
    D_0021DA60 = 0;
  }
  switch (*((s32 *) (s0 + 0x198)))
  {
    case 0:
      if (((D_0021EDD4 == 0) && (D_0021EDD8 == 0)) && (s0 == D_0021DDCC))
    {
      D_21DA60 = 1;
    }
      v1 = *((s32 *) (s0 + 0x19C));
      if ((v1 != 6) && (v1 != 2))
    {
      if ((*((void **) (s0 + 0x56C))) != ((void *) 0))
      {
        ((void (*)(void *, void *, s32, s32)) (*((void **) (s0 + 0x56C))))(s0, D_003D8C90, 0x20, *((s32 *) (s0 + 0x570)));
      }
      func_0048FB70(s0, D_003D8C90, 0x20);
      s0[0x559] = 0;
      return;
    }
      if ((*((s32 *) (s0 + 0x560)) = func_0013BD50(s2, s3, 1, 0)) == 0)
    {
      return;
    }
      *((s32 *) (s0 + 0x564)) = func_0013BD50(s2, s3, 2, 0);
      if ((*((s32 *) (s0 + 0x564))) > 0)
    {
      *((s32 *) (s0 + 0x560)) = *((s32 *) (s0 + 0x564));
    }
      *((s32 *) (s0 + 0x55C)) = 0;
      switch (*((s32 *) (s0 + 0x560)))
    {
      default:
        *((s32 *) (s0 + 0x198)) = 0x63;
        return;

      case 4:
        *((s32 *) (s0 + 0x198)) = 0x28;
        return;

      case 7:
        *((s32 *) (s0 + 0x198)) = 0x46;
        return;

    }


    case 0x28:
      if (func_0013BD50(s2, s3, 2, 0) == 0)
    {
      *((s32 *) (s0 + 0x198)) = 0x63;
      return;
    }
      *((s32 *) (s0 + 0x198)) += 1;

    case 0x29:
      if (func_0013BE88(s2, s3, 1, 3) != 1)
    {
      return;
    }
      *((s32 *) (s0 + 0x198)) += 1;
      return;

    case 0x2A:
      if (func_0013BBD0(s2, s3) == 1)
    {
      *((s32 *) (s0 + 0x198)) -= 1;
    }
      if (func_0013BBD0(s2, s3) == 0)
    {
      *((s32 *) (s0 + 0x198)) = 0;
    }
      return;

    case 0x46:
    {
      u8 *p;
      if (func_0013BC30(s2, s3, -1, 0) == 0)
      {
        *((s32 *) (s0 + 0x198)) = 0x63;
      }
      s0[0x553] = 1;
      s0[0x552] = 0;
      for (i = 2; i < 6; i++)
      {
        p = s0 + 0x552;
        p[i] = 0xFF;
      }

      if (func_0013C008(s2, s3, s0 + 0x552) == 0)
      {
        return;
      }
      *((s32 *) (s0 + 0x198)) += 1;
      return;
    }

    case 0x48:
      if (func_0013C190(s2, s3) == 0)
    {
      *((s32 *) (s0 + 0x55C)) = 0;
      *((s32 *) (s0 + 0x198)) = 0x63;
    }
    else
    {
      *((s32 *) (s0 + 0x198)) = 0x4C;
    }
      return;

    case 0x4C:
      if (func_0013C210(s2, s3) == 0)
    {
      *((s32 *) (s0 + 0x198)) = 0x48;
      return;
    }
      *((s32 *) (s0 + 0x198)) += 1;
      return;

    case 0x47:

    case 0x4D:
      if (func_0013BBD0(s2, s3) == 1)
    {
      *((s32 *) (s0 + 0x198)) -= 1;
    }
      if (func_0013BBD0(s2, s3) == 0)
    {
      *((s32 *) (s0 + 0x198)) += 1;
    }
      return;

    case 0x4E:
      *((s32 *) (s0 + 0x198)) = 0x63;
      return;

  }

  if (s0[0x559] == 0)
  {
    s0[0x550] = func_0013B0F8(s0[0x54C]);
  }
  s0[0x559] = 1;
  v0 = *((s32 *) (s0 + 0x19C));
  if ((v0 != 6) && (v0 != 2))
  {
    return;
  }
  if (func_0013BA20(s2, s3, s0 + 0x574) == 0)
  {
    return;
  }
  s0[0x551] = 0;
  if (s0[0x574] == 0)
  {
    s1 = ((s0[0x575] & 0xF) * 2) + 2;
    if (s1 >= 0x15)
    {
      s1 = 0x14;
    }
    if ((*((void **) (s0 + 0x56C))) != ((void *) 0))
    {
      ((void (*)(void *, void *, s32, s32)) (*((void **) (s0 + 0x56C))))(s0, s0 + 0x574, s1, *((s32 *) (s0 + 0x570)));
    }
    func_0048FB70(s0, s0 + 0x574, s1);
    *((s32 *) (s0 + 0x1DC)) = s0[0x575];
  }
  if ((*((s32 *) (s0 + 0x1DC))) > 0)
  {
    if (((*((s32 *) (s0 + 0x55C))) != 0) && ((*((s32 *) (s0 + 0x1DC))) != (*((s32 *) (s0 + 0x55C)))))
    {
      *((s32 *) (s0 + 0x55C)) = 0;
      *((s32 *) (s0 + 0x198)) = 0;
    }
    else
      if ((*((s32 *) (s0 + 0x1DC))) > 0)
    {
      *((s32 *) (s0 + 0x55C)) = *((s32 *) (s0 + 0x1DC));
    }
  }
  func_0013BF40(s2, s3, s0 + 0x188);
  s0[0x188] = 0;
  s0[0x189] = 0;
}
