#include "common.h"
#include "names/levels.h"

extern s32 gui_element_set_font_level(s32 handle, u32 value);

/* Sets the font of the label and value elements and returns whether either changed. */
s32 mp_spinner_set_font(u8 *spinner, u32 font)
{
    s32 result = 0;
    s32 handle = *(s32 *)(spinner + 0x14);

    if (handle != 0)
        result = gui_element_set_font_level(handle, font);
    handle = *(s32 *)(spinner + 0x5C);
    if (handle != 0)
        result |= gui_element_set_font_level(handle, font);
    return result != 0;
}
