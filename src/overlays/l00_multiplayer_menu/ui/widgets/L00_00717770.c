#include "common.h"

extern s32 func_L00_0069DA50(s32 handle, f32 a, f32 b);

/* Sets the size of the value element, or of the third edit element when there is none. */
s32 func_L00_00717770(void *field, f32 width, f32 height)
{
    s32 handle = *(s32 *)((u8 *)field + 0x5C);
    if (handle == 0) {
        handle = *(s32 *)((u8 *)field + 0x134);
        if (handle == -1)
            return 0;
    }
    return func_L00_0069DA50(handle, width, height);
}
