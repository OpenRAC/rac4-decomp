/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 state;
    s32 f4;
    s32 f8;
    u8 fC;
} SaveDialogState;

extern void gui_id_base_clear(void);
extern s32 memcard_screen_get_state_pal(void);
extern void memcard_screen_set_reply(s32);
extern void save_dialog_dismiss_popup(void);
extern void save_dialog_show_message(u32, s32);
extern void save_select_handle_input(void);
extern void save_select_start_game(void);
extern s32 save_slot_any_used(void);
extern void save_select_refresh(void);
extern void sound_play_by_index(s32, s32, s32);
extern SaveDialogState save_dialog;
extern s32 save_menu_mode;
/* Frames before the dialog leaves state 8: half a second. */
s32 D_0021FAD8 = 25;
extern s32 D_002219F4;
extern u8 D_0021EE98;
extern s32 D_0021EF34;

/* Per-frame update of the save dialog state machine: reads the card status from `memcard_screen_get_state_pal`,
   moves to the next dialog state for the player's answers and card results, then refreshes the
   slots. State 0x1B only runs `gui_id_base_clear`. */
void save_dialog_update(void)
{
  s32 *new_var;
  new_var = &save_menu_mode;
  if (save_dialog.state != 8)
  {
    D_002219F4 = D_0021FAD8;
  }
  if (save_dialog.state == 0x1B)
  {
    gui_id_base_clear();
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
      if (memcard_screen_get_state_pal() == 6)
    {
      save_dialog.fC = 1;
    }
      break;

    default:
      if ((memcard_screen_get_state_pal() == 6) || (save_dialog.fC != 0))
    {
      save_dialog_dismiss_popup();
      save_dialog_show_message(0, 0);
      save_dialog.fC = 0;
    }
      break;

  }

  switch (save_dialog.state)
  {
    case 0:
      if (memcard_screen_get_state_pal() != 6)
    {
      if ((*new_var) == 0)
      {
        save_dialog_show_message(0x14, 0);
      }
      else
      {
        save_dialog_show_message(4, 0);
      }
    }
      break;

    case 1:
      save_select_handle_input();
      break;

    case 4:
      if (memcard_screen_get_state_pal() == 7)
    {
      save_dialog_show_message(5, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 8)
    {
      save_dialog_show_message(5, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 0xB)
    {
      save_dialog_show_message(8, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 0xE)
    {
      save_dialog_show_message(9, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 0x15)
    {
      save_dialog_show_message(0xC, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 1)
    {
      save_dialog_show_message(8, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 0x12)
    {
      save_dialog_show_message(8, 0);
    }
      break;

    case 6:
      if (memcard_screen_get_state_pal() == 8)
    {
      memcard_screen_set_reply(1);
    }
    else
      if (memcard_screen_get_state_pal() == 0x13)
    {
      save_dialog_show_message(7, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 0xB)
    {
      save_dialog_show_message(8, 0);
    }
      break;

    case 8:
      if (memcard_screen_get_state_pal() == 0xE)
    {
      if (--D_002219F4 <= 0)
      {
        D_002219F4 = D_0021FAD8;
        save_dialog_show_message(9, 0);
      }
    }
    else
      if (memcard_screen_get_state_pal() == 0x15)
    {
      save_dialog_show_message(0xC, 0);
    }
    else
      if ((memcard_screen_get_state_pal() == 1) || (memcard_screen_get_state_pal() == 0x12))
    {
      sound_play_by_index(6, 0, 0);
      save_dialog_show_message(1, 0);
    }
      break;

    case 10:
      if (memcard_screen_get_state_pal() == 0xF)
    {
      memcard_screen_set_reply(1);
    }
    else
      if (memcard_screen_get_state_pal() == 0x14)
    {
      sound_play_by_index(4, 0, 0);
      save_dialog_show_message(0xB, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 0x12)
    {
      save_dialog_show_message(1, 0);
    }
      break;

    case 15:
      if (memcard_screen_get_state_pal() == 0x1F)
    {
      memcard_screen_set_reply(1);
    }
    else
      if (memcard_screen_get_state_pal() == 0x19)
    {
      save_dialog_show_message(0x10, 1);
    }
      break;

    case 16:
      if (memcard_screen_get_state_pal() == 1)
    {
      if ((D_0021EE98 != 0) || (D_0021EF34 != 0))
      {
        save_select_start_game();
      }
      else
      {
        save_dialog_show_message(1, 0);
      }
    }
    else
      if (memcard_screen_get_state_pal() == 0x18)
    {
      save_dialog_show_message(0x11, 0);
    }
      break;

    case 20:
      if (memcard_screen_get_state_pal() == 7)
    {
      save_dialog_show_message(0x16, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 8)
    {
      save_dialog_show_message(0x16, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 0xE)
    {
      save_dialog_show_message(0x16, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 0x15)
    {
      save_dialog_show_message(0x16, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 0xB)
    {
      save_dialog_show_message(0x15, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 1)
    {
      save_dialog_show_message(0x15, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 0x12)
    {
      save_dialog_show_message(0x15, 0);
    }
      break;

    case 21:
      if (memcard_screen_get_state_pal() == 0xE)
    {
      save_dialog_show_message(0x16, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 0x15)
    {
      save_dialog_show_message(0x16, 0);
    }
    else
      if ((memcard_screen_get_state_pal() == 1) || (memcard_screen_get_state_pal() == 0x12))
    {
      if (save_slot_any_used() != 0)
      {
        sound_play_by_index(6, 0, 0);
        save_dialog_show_message(1, 0);
      }
      else
      {
        save_dialog_show_message(0x16, 0);
      }
    }
      break;

    case 24:
      if (memcard_screen_get_state_pal() == 0x17)
    {
      save_dialog_show_message(0x19, 1);
    }
      break;

    case 25:
      if (memcard_screen_get_state_pal() == 1)
    {
      save_dialog_show_message(1, 0);
    }
    else
      if (memcard_screen_get_state_pal() == 0x16)
    {
      save_dialog_show_message(0x1A, 0);
    }
      break;

    case 26:
      break;

  }

  save_select_refresh();
}
