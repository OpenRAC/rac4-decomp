/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/levels.h"

s32 gui_element_set_color_level(s32, s32, void *, s32);       /* extern */

/* Stores the color and applies it to the active sprite element; returns 0 when that sprite is
   unset. */
s32 mp_image_widget_set_color(void *widget, s32 color) {
  s32 *temp_4;
  void *new_var;
  new_var = widget + 0x64;
  temp_4 = new_var - (-((*((s32 *) (((u8 *) widget) + 0x74))) * 4));
  if ((*temp_4) != (-1))
  {
    *((s32 *) (((u8 *) widget) + 0x7C)) = color;
    return gui_element_set_color_level(*temp_4, color, widget, color);
  }
  return 0;
}
