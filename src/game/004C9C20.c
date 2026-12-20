/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

typedef struct {
    s32 state;
    s32 f4;
    s32 f8;
    u8 fC;
} DialogState;

extern void func_005014B0(void);
extern s32 func_00465C08(void);
extern void func_00465F10(s32);
extern void func_004CA888(void);
extern void func_004CA1D0(u32, s32);
extern void func_004CA5B8(void);
extern void func_004CA818(void);
extern s32 func_004CAF50(void);
extern void func_004CA948(void);
extern void func_004E21D8(s32, s32, s32);
extern DialogState D_0030E9D8;
extern s32 D_0021FA28;
extern u8 D_0021EE18;
extern s32 D_0021EEB4;

void func_004C9C20(void)
{
  s32 *new_var;
  new_var = &D_0021FA28;
  if (D_0030E9D8.state == 0x1B)
  {
    func_005014B0();
    return;
  }
  switch (D_0030E9D8.state)
  {
    case 0:

    case 3:

    case 7:

    case 11:

    case 17:

    case 26:
      if (func_00465C08() == 6)
    {
      D_0030E9D8.fC = 1;
    }
      break;

    default:
      if ((func_00465C08() == 6) || (D_0030E9D8.fC != 0))
    {
      func_004CA888();
      func_004CA1D0(0, 0);
      D_0030E9D8.fC = 0;
    }
      break;

  }

  switch (D_0030E9D8.state)
  {
    case 0:
      if (func_00465C08() != 6)
    {
      if ((*new_var) == 0)
      {
        func_004CA1D0(0x14, 0);
      }
      else
      {
        func_004CA1D0(4, 0);
      }
    }
      break;

    case 1:
      func_004CA5B8();
      break;

    case 4:
      if (func_00465C08() == 7)
    {
      func_004CA1D0(5, 0);
    }
    else
      if (func_00465C08() == 8)
    {
      func_004CA1D0(5, 0);
    }
    else
      if (func_00465C08() == 0xB)
    {
      func_004CA1D0(8, 0);
    }
    else
      if (func_00465C08() == 0xE)
    {
      func_004CA1D0(9, 0);
    }
    else
      if (func_00465C08() == 0x15)
    {
      func_004CA1D0(0xC, 0);
    }
    else
      if (func_00465C08() == 1)
    {
      func_004CA1D0(8, 0);
    }
    else
      if (func_00465C08() == 0x12)
    {
      func_004CA1D0(8, 0);
    }
      break;

    case 6:
      if (func_00465C08() == 8)
    {
      func_00465F10(1);
    }
    else
      if (func_00465C08() == 0x13)
    {
      func_004CA1D0(7, 0);
    }
    else
      if (func_00465C08() == 0xB)
    {
      func_004CA1D0(8, 0);
    }
      break;

    case 8:
      if (func_00465C08() == 0xE)
    {
      func_004CA1D0(9, 0);
    }
    else
      if (func_00465C08() == 0x15)
    {
      func_004CA1D0(0xC, 0);
    }
    else
      if ((func_00465C08() == 1) || (func_00465C08() == 0x12))
    {
      func_004E21D8(6, 0, 0);
      func_004CA1D0(1, 0);
    }
      break;

    case 10:
      if (func_00465C08() == 0xF)
    {
      func_00465F10(1);
    }
    else
      if (func_00465C08() == 0x14)
    {
      func_004E21D8(4, 0, 0);
      func_004CA1D0(0xB, 0);
    }
    else
      if (func_00465C08() == 0x12)
    {
      func_004CA1D0(1, 0);
    }
      break;

    case 15:
      if (func_00465C08() == 0x1F)
    {
      func_00465F10(1);
    }
    else
      if (func_00465C08() == 0x19)
    {
      func_004CA1D0(0x10, 1);
    }
      break;

    case 16:
      if (func_00465C08() == 1)
    {
      if ((D_0021EE18 != 0) || (D_0021EEB4 != 0))
      {
        func_004CA818();
      }
      else
      {
        func_004CA1D0(1, 0);
      }
    }
    else
      if (func_00465C08() == 0x18)
    {
      func_004CA1D0(0x11, 0);
    }
      break;

    case 20:
      if (func_00465C08() == 7)
    {
      func_004CA1D0(0x16, 0);
    }
    else
      if (func_00465C08() == 8)
    {
      func_004CA1D0(0x16, 0);
    }
    else
      if (func_00465C08() == 0xE)
    {
      func_004CA1D0(0x16, 0);
    }
    else
      if (func_00465C08() == 0x15)
    {
      func_004CA1D0(0x16, 0);
    }
    else
      if (func_00465C08() == 0xB)
    {
      func_004CA1D0(0x15, 0);
    }
    else
      if (func_00465C08() == 1)
    {
      func_004CA1D0(0x15, 0);
    }
    else
      if (func_00465C08() == 0x12)
    {
      func_004CA1D0(0x15, 0);
    }
      break;

    case 21:
      if (func_00465C08() == 0xE)
    {
      func_004CA1D0(0x16, 0);
    }
    else
      if (func_00465C08() == 0x15)
    {
      func_004CA1D0(0x16, 0);
    }
    else
      if ((func_00465C08() == 1) || (func_00465C08() == 0x12))
    {
      if (func_004CAF50() != 0)
      {
        func_004E21D8(6, 0, 0);
        func_004CA1D0(1, 0);
      }
      else
      {
        func_004CA1D0(0x16, 0);
      }
    }
      break;

    case 24:
      if (func_00465C08() == 0x17)
    {
      func_004CA1D0(0x19, 1);
    }
      break;

    case 25:
      if (func_00465C08() == 1)
    {
      func_004CA1D0(1, 0);
    }
    else
      if (func_00465C08() == 0x16)
    {
      func_004CA1D0(0x1A, 0);
    }
      break;

    case 26:
      break;

  }

  func_004CA948();
}
