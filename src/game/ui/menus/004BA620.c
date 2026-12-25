#include "common.h"
#include "names/game.h"

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_context_current(void);

extern u8 D_003D9528[];
extern s32 D_2217E0;
extern u8 D_30A490[];

/* Colors the two elements of the current player's selected tab on the second options page:
   bright when enabled, dimmer otherwise. */
void func_004BA620(void)
{
  u8 *states;
  s32 tab_offset;
  u8 enabled;
  u32 color;
  states = D_30A490;
  states = states - (-(gui_context_current() * 0x14));
  tab_offset = (*((s32 *) (states + 4))) * 0x14;
  enabled = D_003D9528[tab_offset];
  color = (enabled != 0) ? (0x80808080) : (0x80404040);
  gui_element_set_color(ui_id_offset(&D_2217E0, *((s32 *) ((D_003D9528 + tab_offset) + 8))), color);
  gui_element_set_color(ui_id_offset(&D_2217E0, *((s32 *) ((D_003D9528 + tab_offset) + 0xC))), color);
}
