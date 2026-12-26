/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/levels.h"

extern s32 func_0069D6C0(s32 handle, u32 value);

/* Sets the font of the element if it exists and returns the result, else 0. */
s32 mp_text_line_set_font(void *line, u32 font)
{
    s32 handle = *(s32 *)((u8 *)line + 0x14);

    if (handle != 0xFFFFFFFF) {
        return func_0069D6C0(handle, font);
    }
    return 0;
}
