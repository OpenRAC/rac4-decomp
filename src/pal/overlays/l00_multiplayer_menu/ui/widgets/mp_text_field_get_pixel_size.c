#include "common.h"
#include "names/pal/levels.h"

void *gui_element_find_level_pal(s32);

/* Returns 512 times the scale of the element whose id is the argument ORed with the widget's id
   base. */
s32 mp_text_field_get_pixel_size(void *widget, s32 element_id) {
    return (s32) ((*(f32 *)((s8 *)(gui_element_find_level_pal(element_id | (*(s32 *)((s8 *)(widget) + (0x10))))) + (0x1C))) * 512.0f);
}
