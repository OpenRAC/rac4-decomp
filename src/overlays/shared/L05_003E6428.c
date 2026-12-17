/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    u8 pad0[0x128];
    s32 f128;
    f32 f12C;
    f32 f130;
} Inner_3E6428;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Inner_3E6428 *fAC;
    u8 padB0[0xE];
    u8 fBE;
} Arg_3E6428;

s32 func_L05_003E66C0(Arg_3E6428 *);
s32 func_003E6708(Arg_3E6428 *);
s32 func_L05_003E6A18(Arg_3E6428 *);
void func_00568B98(Arg_3E6428 *, s32, s32);
void func_005FD288(s32, s32, Arg_3E6428 *);
s32 func_00534098(s32 *);
f32 func_00568D70(f32, f32, f32);
s32 func_005FCC78(s32, Arg_3E6428 *);
void func_005FCCD0(s32, Arg_3E6428 *);
void func_L05_003E68B8(Arg_3E6428 *);

static inline s32 set_be_flag(Arg_3E6428 *s0) {
    u8 v = s0->fBE;
    if ((v ^ 1) & 1) {
        s0->fBE = v | 1;
        return 1;
    }
    return 0;
}

void func_L05_003E6428(Arg_3E6428 *s0)
{
  s32 new_var;
  Inner_3E6428 *s1 = s0->fAC;
  if (func_L05_003E66C0(s0) != 0)
  {
    return;
  }
  if (func_003E6708(s0) != 0)
  {
    return;
  }
  switch (s0->f20)
  {
    case 1:
      if (set_be_flag(s0))
    {
      s1->f130 = 0.0f;
    }
      if (func_L05_003E6A18(s0) != 0)
    {
      func_00568B98(s0, 2, -1);
    }
      break;

    case 2:
      if (set_be_flag(s0))
    {
      s1->f128 = 0x1E;
      s1->f12C = 1.0f / 30.0f;
      func_005FD288(0, 0, s0);
    }
      func_00534098(&s1->f128);
      new_var = s1->f128;
      s1->f130 = func_00568D70(1.0f, 0.0f, ((f32) new_var) * s1->f12C);
      if (s1->f130 >= 1.0f)
    {
      func_00568B98(s0, 3, -1);
    }
      break;

    case 3:
      if (set_be_flag(s0))
    {
      s1->f128 = 0x3C;
      s1->f130 = 1.0f;
    }
      if (func_005FCC78(2, s0) == 0)
    {
      func_005FD288(2, 4, s0);
    }
      if (func_00534098(&s1->f128) != 0)
    {
      if (func_L05_003E6A18(s0) == 0)
      {
        func_00568B98(s0, 4, -1);
      }
    }
      break;

    case 4:
      if (set_be_flag(s0))
    {
      s1->f128 = 0x1E;
      s1->f12C = 1.0f / 30.0f;
      func_005FCCD0(2, s0);
      func_005FD288(1, 0, s0);
    }
      func_00534098(&s1->f128);
      s1->f130 = func_00568D70(0.0f, 1.0f, ((f32) s1->f128) * s1->f12C);
      if (s1->f130 <= 0.0f)
    {
      func_00568B98(s0, 1, -1);
    }

    case 5:
      break;

  }

  func_L05_003E68B8(s0);
}
