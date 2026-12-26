/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"

extern s32 gui_element_set_font_level(s32 handle, u32 value);

/* Invoke the object's callback when its handle is valid. */
s32 mp_text_line_set_font(void *line, u32 font)
{
    s32 handle = *(s32 *)((u8 *)line + 0x14);

    if (handle != 0xFFFFFFFF) {
        return gui_element_set_font_level(handle, font);
    }
    return 0;
}
