/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 state;
    s32 f4;
    s32 f8;
    u8 fC;
} DialogState;

extern void func_00502520(void);
extern s32 func_00466450(void);
extern void func_00466758(s32);
extern void func_004CB720(void);
extern void func_004CB038(u32, s32);
extern void func_004CB450(void);
extern void func_004CB6B0(void);
extern s32 func_004CBDF0(void);
extern void func_004CB7E0(void);
extern void func_004E3138(s32, s32, s32);
extern DialogState save_dialog;
extern s32 save_menu_mode;
/* Frames before the dialog leaves state 8: half a second. */
s32 D_0021FAD8 = 25;
extern s32 D_002219F4;
extern u8 D_0021EE98;
extern s32 D_0021EF34;

/* Per-frame update of the save dialog state machine: reads the card status from func_00466450,
   moves to the next dialog state for the player's answers and card results, then refreshes the
   slots. State 0x1B only runs func_00502520. */
void func_004CAA48(void)
{
  s32 *new_var;
  new_var = &save_menu_mode;
  if (save_dialog.state != 8)
  {
    D_002219F4 = D_0021FAD8;
  }
  if (save_dialog.state == 0x1B)
  {
    func_00502520();
    return;
  }
  switch (save_dialog.state)
  {
    case 0:

    case 3:

    case 7:

    case 11:

    case 17:

    case 26:
      if (func_00466450() == 6)
    {
      save_dialog.fC = 1;
    }
      break;

    default:
      if ((func_00466450() == 6) || (save_dialog.fC != 0))
    {
      func_004CB720();
      func_004CB038(0, 0);
      save_dialog.fC = 0;
    }
      break;

  }

  switch (save_dialog.state)
  {
    case 0:
      if (func_00466450() != 6)
    {
      if ((*new_var) == 0)
      {
        func_004CB038(0x14, 0);
      }
      else
      {
        func_004CB038(4, 0);
      }
    }
      break;

    case 1:
      func_004CB450();
      break;

    case 4:
      if (func_00466450() == 7)
    {
      func_004CB038(5, 0);
    }
    else
      if (func_00466450() == 8)
    {
      func_004CB038(5, 0);
    }
    else
      if (func_00466450() == 0xB)
    {
      func_004CB038(8, 0);
    }
    else
      if (func_00466450() == 0xE)
    {
      func_004CB038(9, 0);
    }
    else
      if (func_00466450() == 0x15)
    {
      func_004CB038(0xC, 0);
    }
    else
      if (func_00466450() == 1)
    {
      func_004CB038(8, 0);
    }
    else
      if (func_00466450() == 0x12)
    {
      func_004CB038(8, 0);
    }
      break;

    case 6:
      if (func_00466450() == 8)
    {
      func_00466758(1);
    }
    else
      if (func_00466450() == 0x13)
    {
      func_004CB038(7, 0);
    }
    else
      if (func_00466450() == 0xB)
    {
      func_004CB038(8, 0);
    }
      break;

    case 8:
      if (func_00466450() == 0xE)
    {
      if (--D_002219F4 <= 0)
      {
        D_002219F4 = D_0021FAD8;
        func_004CB038(9, 0);
      }
    }
    else
      if (func_00466450() == 0x15)
    {
      func_004CB038(0xC, 0);
    }
    else
      if ((func_00466450() == 1) || (func_00466450() == 0x12))
    {
      func_004E3138(6, 0, 0);
      func_004CB038(1, 0);
    }
      break;

    case 10:
      if (func_00466450() == 0xF)
    {
      func_00466758(1);
    }
    else
      if (func_00466450() == 0x14)
    {
      func_004E3138(4, 0, 0);
      func_004CB038(0xB, 0);
    }
    else
      if (func_00466450() == 0x12)
    {
      func_004CB038(1, 0);
    }
      break;

    case 15:
      if (func_00466450() == 0x1F)
    {
      func_00466758(1);
    }
    else
      if (func_00466450() == 0x19)
    {
      func_004CB038(0x10, 1);
    }
      break;

    case 16:
      if (func_00466450() == 1)
    {
      if ((D_0021EE98 != 0) || (D_0021EF34 != 0))
      {
        func_004CB6B0();
      }
      else
      {
        func_004CB038(1, 0);
      }
    }
    else
      if (func_00466450() == 0x18)
    {
      func_004CB038(0x11, 0);
    }
      break;

    case 20:
      if (func_00466450() == 7)
    {
      func_004CB038(0x16, 0);
    }
    else
      if (func_00466450() == 8)
    {
      func_004CB038(0x16, 0);
    }
    else
      if (func_00466450() == 0xE)
    {
      func_004CB038(0x16, 0);
    }
    else
      if (func_00466450() == 0x15)
    {
      func_004CB038(0x16, 0);
    }
    else
      if (func_00466450() == 0xB)
    {
      func_004CB038(0x15, 0);
    }
    else
      if (func_00466450() == 1)
    {
      func_004CB038(0x15, 0);
    }
    else
      if (func_00466450() == 0x12)
    {
      func_004CB038(0x15, 0);
    }
      break;

    case 21:
      if (func_00466450() == 0xE)
    {
      func_004CB038(0x16, 0);
    }
    else
      if (func_00466450() == 0x15)
    {
      func_004CB038(0x16, 0);
    }
    else
      if ((func_00466450() == 1) || (func_00466450() == 0x12))
    {
      if (func_004CBDF0() != 0)
      {
        func_004E3138(6, 0, 0);
        func_004CB038(1, 0);
      }
      else
      {
        func_004CB038(0x16, 0);
      }
    }
      break;

    case 24:
      if (func_00466450() == 0x17)
    {
      func_004CB038(0x19, 1);
    }
      break;

    case 25:
      if (func_00466450() == 1)
    {
      func_004CB038(1, 0);
    }
    else
      if (func_00466450() == 0x16)
    {
      func_004CB038(0x1A, 0);
    }
      break;

    case 26:
      break;

  }

  func_004CB7E0();
}
