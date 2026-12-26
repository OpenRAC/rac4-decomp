#include "common.h"
#include "names/pal/levels.h"

void *gui_element_find_level_pal(s32);

/* Returns 512 times the scale of the element whose id is the argument ORed with the word at
   +0x45C. */
s32 mp_list_box_get_pixel_size(void *widget, s32 element_id) {
    return (s32) ((*(f32 *)((s8 *)(gui_element_find_level_pal(element_id | (*(s32 *)((s8 *)(widget) + (0x45C))))) + (0x1C))) * 512.0f);
}
