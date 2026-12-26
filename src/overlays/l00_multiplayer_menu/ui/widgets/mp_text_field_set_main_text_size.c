#include "common.h"
#include "names/levels.h"

extern s32 gui_element_set_size_level(s32 handle, f32 a, f32 b);

/* Sets the size of the value element, or of the third edit element when there is none. */
s32 mp_text_field_set_main_text_size(void *field, f32 width, f32 height)
{
    s32 handle = *(s32 *)((u8 *)field + 0x5C);
    if (handle == 0) {
        handle = *(s32 *)((u8 *)field + 0x134);
        if (handle == -1)
            return 0;
    }
    return gui_element_set_size_level(handle, width, height);
}
