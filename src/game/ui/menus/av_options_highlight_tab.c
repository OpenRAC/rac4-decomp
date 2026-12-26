#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_context_current(void);

extern u8 av_options_tabs[];
extern s32 av_options_page_short;
extern u8 av_options_states_short[];

/* Colors the two elements of the current player's selected tab on the second options page:
   bright when enabled, dimmer otherwise. */
void av_options_highlight_tab(void)
{
  u8 *states;
  s32 tab_offset;
  u8 enabled;
  u32 color;
  states = av_options_states_short;
  states = states - (-(gui_context_current() * 0x14));
  tab_offset = (*((s32 *) (states + 4))) * 0x14;
  enabled = av_options_tabs[tab_offset];
  color = (enabled != 0) ? (0x80808080) : (0x80404040);
  gui_element_set_color(ui_id_offset(&av_options_page_short, *((s32 *) ((av_options_tabs + tab_offset) + 8))), color);
  gui_element_set_color(ui_id_offset(&av_options_page_short, *((s32 *) ((av_options_tabs + tab_offset) + 0xC))), color);
}
