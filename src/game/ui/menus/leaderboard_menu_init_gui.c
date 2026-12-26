#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern void libc_sprintf(void *, void *, void *, void *);
extern void *text_get(s32);
extern s32 asset_cache_request(void *, s32);
extern s32 ui_id_offset(s32 *, s32);
extern void gui_layout_instantiate(s32 *, s32, s32);
extern s32 gui_element_set_text(s32, void *);
extern void gui_element_set_image_index(s32, s32);
extern s32 gui_context_current(void);
extern void gui_set_page_root(s32, s32);
extern void gui_image_set_source(s32, s32);
extern u8 leaderboard_menu_row_format[];
extern u8 leaderboard_menu_image_asset[];
extern s32 leaderboard_menu_gui;
extern u8 leaderboard_menu_prompt_text[];
extern u8 leaderboard_menus[];
/* Instantiates layout 0x35 for the current player's leaderboard screen, requests its picture and
   sets its headings and prompts. */
void leaderboard_menu_init_gui(void)
{
  void *temp_s2;
  void *text;
  u8 *format;
  s32 temp_s0_2;
  s32 temp_s0_3;
  s32 temp_s0_4;
  s32 temp_s0_5;
  u8 (*new_var)[];
  s32 temp_s0_6;
  u8 *page;
  page = (gui_context_current() * 0x528) + leaderboard_menus;
  gui_layout_instantiate(&leaderboard_menu_gui, 0x35, -1);
  gui_set_page_root(0xF, leaderboard_menu_gui);
  *((s32 *) (page + 8)) = asset_cache_request(&leaderboard_menu_image_asset, -1);
  gui_element_set_image_index(ui_id_offset(&leaderboard_menu_gui, 4), 1);
  gui_image_set_source(ui_id_offset(&leaderboard_menu_gui, 4), *((s32 *) (page + 8)));
  gui_element_set_text(ui_id_offset(&leaderboard_menu_gui, 0xB), text_get(0x31DE));
  gui_element_set_text(ui_id_offset(&leaderboard_menu_gui, 0xA), text_get(0x31DB));
  gui_element_set_text(ui_id_offset(&leaderboard_menu_gui, 8), text_get(0x31DC));
  gui_element_set_text(ui_id_offset(&leaderboard_menu_gui, 9), text_get(0x31DD));
  temp_s0_6 = ui_id_offset(&leaderboard_menu_gui, 0xD);
  text = text_get(0x3469);
  gui_element_set_text(temp_s0_6, text);
  new_var = &leaderboard_menu_prompt_text;
  format = leaderboard_menu_row_format;
  temp_s2 = text_get(0x3467);
  libc_sprintf(new_var, format, temp_s2, text_get(0x2350));
  gui_element_set_text(ui_id_offset(&leaderboard_menu_gui, 0xC), &leaderboard_menu_prompt_text);
}
