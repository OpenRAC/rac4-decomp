#include "common.h"
#include "names/levels.h"

extern u8 *gui_element_find_level(s32);

/* Returns 512 times the scale of the element whose id is the argument ORed with the widget's id
   base. */
s32 mp_label_get_pixel_size(u8 *label, s32 element_id) {
    return *(f32 *)(gui_element_find_level(element_id | *(s32 *)(label + 0x10)) + 0x1C) * 512.0f;
}
