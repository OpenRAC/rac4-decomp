#include "common.h"
#include "names/core.h"
#include "names/game.h"
extern void libc_sprintf(void *, void *, void *, void *);
extern void *text_get(s32);
extern s32 func_00499CA0(void *, s32);
extern s32 ui_id_offset(s32 *, s32);
extern void func_00501638(s32 *, s32, s32);
extern s32 gui_element_set_text(s32, void *);
extern void gui_element_set_image_index(s32, s32);
extern s32 gui_context_current(void);
extern void func_00505B70(s32, s32);
extern void func_00506120(s32, s32);
extern u8 D_0021FC18[];
extern u8 D_001CE1A8[];
extern s32 D_00221B08;
extern u8 D_0031E858[];
extern u8 D_0031E898[];
/* Instantiates layout 0x35 for the current player's leaderboard screen, requests its picture and
   sets its headings and prompts. */
void func_004D7998(void)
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
  page = (gui_context_current() * 0x528) + D_0031E898;
  func_00501638(&D_00221B08, 0x35, -1);
  func_00505B70(0xF, D_00221B08);
  *((s32 *) (page + 8)) = func_00499CA0(&D_001CE1A8, -1);
  gui_element_set_image_index(ui_id_offset(&D_00221B08, 4), 1);
  func_00506120(ui_id_offset(&D_00221B08, 4), *((s32 *) (page + 8)));
  gui_element_set_text(ui_id_offset(&D_00221B08, 0xB), text_get(0x31DE));
  gui_element_set_text(ui_id_offset(&D_00221B08, 0xA), text_get(0x31DB));
  gui_element_set_text(ui_id_offset(&D_00221B08, 8), text_get(0x31DC));
  gui_element_set_text(ui_id_offset(&D_00221B08, 9), text_get(0x31DD));
  temp_s0_6 = ui_id_offset(&D_00221B08, 0xD);
  text = text_get(0x3469);
  gui_element_set_text(temp_s0_6, text);
  new_var = &D_0031E858;
  format = D_0021FC18;
  temp_s2 = text_get(0x3467);
  libc_sprintf(new_var, format, temp_s2, text_get(0x2350));
  gui_element_set_text(ui_id_offset(&D_00221B08, 0xC), &D_0031E858);
}
