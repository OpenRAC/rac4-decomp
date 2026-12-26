/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 blend;
    f32 delta_x;
    f32 delta_y;
    f32 delta_width;
    f32 delta_height;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    f32 f24;
    f32 fade;
    f32 f2C;
    f32 corner_fade;
} UiBoxRect; /* 0x34 */

extern UiBoxRect ui_full_screen_boxes[];
extern UiBoxRect ui_player_boxes[];
extern u8 D_00306F28[];

extern s32 gui_context_current(void);
extern void gui_context_select(s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_element_set_color(s32, u32);
extern u32 ui_palette_get_color(s32, s32);
extern void gui_element_set_corner_colors(s32, u32, u32, u32, u32);

/* Places and colors the GUI elements of one box from its animated rectangle and fade, including
   the two corner pieces when enabled. */
void ui_box_draw(s32 context, s32 box_index)
{
  UiBoxRect *box;
  s32 saved_context;
  u32 *new_var;
  s32 s4;
  s32 s0;
  u32 c0;
  u32 c1;
  u32 c2;
  f32 f24;
  f32 f25;
  f32 f26;
  f32 f27;
  f32 f22;
  f32 f23;
  f32 f20;
  f32 f21;
  f32 f7;
  if (context == 4)
  {
    box = &ui_full_screen_boxes[box_index];
  }
  else
  {
    box = (UiBoxRect *) ((((u8 *) ui_player_boxes) + (context << 9)) + (box_index * 0x34));
  }
  saved_context = gui_context_current();
  gui_context_select((D_00306F28[0]) ? (4) : (context));
  s4 = (0x100001 + (context << 6)) + (box_index << 3);
  gui_element_set_visible(s4 + 1, box->fade > 0.0f);
  if (box->fade > 0.0f)
  {
    f32 f0 = box->blend;
    f32 dz = box->delta_width * f0;
    f32 dw;
    f32 dx;
    f32 dy;
    f7 = (1.0f - box->fade) * 0.1f;
    dw = box->delta_height * f0;
    dx = box->delta_x * f0;
    dy = box->delta_y * f0;
    f24 = (box->width + dz) + f7;
    f25 = (box->height + dw) + (f7 * 1.33333f);
    f26 = box->x + dx;
    f27 = box->y + dy;
    if (box->corner_fade > 0.0f)
    {
      u32 col;
      f32 f1 = box->corner_fade * 0.0f;
      f24 += f1;
      f25 += f1 * 1.33333f;
      col = (s32) ((box->fade * box->corner_fade) * 128.0f);
      new_var = &col;
      col = (col << 24) | 0xD0D0D0;
      gui_element_set_visible(s4 + 3, 1);
      gui_element_set_position(s4 + 3, f26, f27);
      gui_element_set_size(s4 + 3, f24 + 0.008f, f25 + 0.008f);
      gui_element_set_color(s4 + 3, col);
      f22 = 0.01f - ((1.0f - box->corner_fade) * 0.1f);
      f23 = f22 * 1.33333f;
      col = (s32) ((box->fade * box->corner_fade) * 128.0f);
      col = (col << 24) | 0xD0D0D0;
      gui_element_set_visible(s4 + 4, 1);
      f20 = f24 * 0.5f;
      f21 = f25 * 0.5f;
      gui_element_set_position(s4 + 4, (f26 - f20) + f22, (f27 - f21) + f23);
      gui_element_set_color(s4 + 4, *new_var);
      gui_element_set_visible(s4 + 5, 1);
      gui_element_set_position(s4 + 5, (f26 + f20) - f22, (f27 + f21) - f23);
      gui_element_set_color(s4 + 5, col);
    }
    else
    {
      gui_element_set_visible(s4 + 3, 0);
      gui_element_set_visible(s4 + 4, 0);
      gui_element_set_visible(s4 + 5, 0);
    }
    c0 = ui_palette_get_color(1, 0);
    c0 = (((s32) (((f32) (c0 >> 24)) * (box->fade * 0.75f))) << 24) | (c0 & 0xFFFFFF);
    c1 = ui_palette_get_color(1, 1);
    c1 = (((s32) (((f32) (c1 >> 24)) * (box->fade * 0.75f))) << 24) | (c1 & 0xFFFFFF);
    c2 = ui_palette_get_color(1, 2);
    c2 = (((s32) (((f32) (c2 >> 24)) * (box->fade * 0.75f))) << 24) | (c2 & 0xFFFFFF);
    s0 = ((0x100001 + (context << 6)) + (box_index << 3)) + 2;
    gui_element_set_position(s0, f26, f27);
    gui_element_set_size(s0, f24, f25);
    gui_element_set_color(s0, c0);
    gui_element_set_corner_colors(s0, c2, c0, c0, c1);
  }
  gui_context_select(saved_context);
}
