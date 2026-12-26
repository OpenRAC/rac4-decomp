#include "common.h"
#include "names/levels.h"

extern void *gui_element_find_level(s32);
/* Returns the scale of the element held at +0x5C. */
f32 mp_text_field_get_value_element_scale (void *widget) {
    void *q = gui_element_find_level(*(s32*)((u8*)widget + 0x5c));
    return *(f32*)((u8*)q + 0x1c);
}
