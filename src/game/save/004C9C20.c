/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 state;
    s32 f4;
    s32 f8;
    u8 fC;
} DialogState;

extern void func_005014B0(void);
extern s32 memcard_screen_get_state(void);
extern void func_00465F10(s32);
extern void func_004CA888(void);
extern void func_004CA1D0(u32, s32);
extern void func_004CA5B8(void);
extern void func_004CA818(void);
extern s32 func_004CAF50(void);
extern void func_004CA948(void);
extern void func_004E21D8(s32, s32, s32);
extern DialogState save_dialog;
extern s32 save_menu_mode;
extern u8 D_0021EE18;
extern s32 D_0021EEB4;

/* Per-frame update of the save dialog state machine: reads the card status from `memcard_screen_get_state`,
   moves to the next dialog state for the player's answers and card results, then refreshes the
   slots. State 0x1B only runs func_005014B0. */
void func_004C9C20(void)
{
  s32 *new_var;
  new_var = &save_menu_mode;
  if (save_dialog.state == 0x1B)
  {
    func_005014B0();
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
      if (memcard_screen_get_state() == 6)
    {
      save_dialog.fC = 1;
    }
      break;

    default:
      if ((memcard_screen_get_state() == 6) || (save_dialog.fC != 0))
    {
      func_004CA888();
      func_004CA1D0(0, 0);
      save_dialog.fC = 0;
    }
      break;

  }

  switch (save_dialog.state)
  {
    case 0:
      if (memcard_screen_get_state() != 6)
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
      if (memcard_screen_get_state() == 7)
    {
      func_004CA1D0(5, 0);
    }
    else
      if (memcard_screen_get_state() == 8)
    {
      func_004CA1D0(5, 0);
    }
    else
      if (memcard_screen_get_state() == 0xB)
    {
      func_004CA1D0(8, 0);
    }
    else
      if (memcard_screen_get_state() == 0xE)
    {
      func_004CA1D0(9, 0);
    }
    else
      if (memcard_screen_get_state() == 0x15)
    {
      func_004CA1D0(0xC, 0);
    }
    else
      if (memcard_screen_get_state() == 1)
    {
      func_004CA1D0(8, 0);
    }
    else
      if (memcard_screen_get_state() == 0x12)
    {
      func_004CA1D0(8, 0);
    }
      break;

    case 6:
      if (memcard_screen_get_state() == 8)
    {
      func_00465F10(1);
    }
    else
      if (memcard_screen_get_state() == 0x13)
    {
      func_004CA1D0(7, 0);
    }
    else
      if (memcard_screen_get_state() == 0xB)
    {
      func_004CA1D0(8, 0);
    }
      break;

    case 8:
      if (memcard_screen_get_state() == 0xE)
    {
      func_004CA1D0(9, 0);
    }
    else
      if (memcard_screen_get_state() == 0x15)
    {
      func_004CA1D0(0xC, 0);
    }
    else
      if ((memcard_screen_get_state() == 1) || (memcard_screen_get_state() == 0x12))
    {
      func_004E21D8(6, 0, 0);
      func_004CA1D0(1, 0);
    }
      break;

    case 10:
      if (memcard_screen_get_state() == 0xF)
    {
      func_00465F10(1);
    }
    else
      if (memcard_screen_get_state() == 0x14)
    {
      func_004E21D8(4, 0, 0);
      func_004CA1D0(0xB, 0);
    }
    else
      if (memcard_screen_get_state() == 0x12)
    {
      func_004CA1D0(1, 0);
    }
      break;

    case 15:
      if (memcard_screen_get_state() == 0x1F)
    {
      func_00465F10(1);
    }
    else
      if (memcard_screen_get_state() == 0x19)
    {
      func_004CA1D0(0x10, 1);
    }
      break;

    case 16:
      if (memcard_screen_get_state() == 1)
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
      if (memcard_screen_get_state() == 0x18)
    {
      func_004CA1D0(0x11, 0);
    }
      break;

    case 20:
      if (memcard_screen_get_state() == 7)
    {
      func_004CA1D0(0x16, 0);
    }
    else
      if (memcard_screen_get_state() == 8)
    {
      func_004CA1D0(0x16, 0);
    }
    else
      if (memcard_screen_get_state() == 0xE)
    {
      func_004CA1D0(0x16, 0);
    }
    else
      if (memcard_screen_get_state() == 0x15)
    {
      func_004CA1D0(0x16, 0);
    }
    else
      if (memcard_screen_get_state() == 0xB)
    {
      func_004CA1D0(0x15, 0);
    }
    else
      if (memcard_screen_get_state() == 1)
    {
      func_004CA1D0(0x15, 0);
    }
    else
      if (memcard_screen_get_state() == 0x12)
    {
      func_004CA1D0(0x15, 0);
    }
      break;

    case 21:
      if (memcard_screen_get_state() == 0xE)
    {
      func_004CA1D0(0x16, 0);
    }
    else
      if (memcard_screen_get_state() == 0x15)
    {
      func_004CA1D0(0x16, 0);
    }
    else
      if ((memcard_screen_get_state() == 1) || (memcard_screen_get_state() == 0x12))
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
      if (memcard_screen_get_state() == 0x17)
    {
      func_004CA1D0(0x19, 1);
    }
      break;

    case 25:
      if (memcard_screen_get_state() == 1)
    {
      func_004CA1D0(1, 0);
    }
    else
      if (memcard_screen_get_state() == 0x16)
    {
      func_004CA1D0(0x1A, 0);
    }
      break;

    case 26:
      break;

  }

  func_004CA948();
}
