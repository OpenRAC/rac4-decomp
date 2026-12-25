#include "common.h"

extern char D_004A2FA8[];

/* Checks that a crypto object's self pointer (+0x2C) and type tag (+0x28) are right; null
   passes. Returns 0 when valid, else 0x212. */
s32 func_003FF868__pal(s32 object)
{
    s32 result = 0;

    if (object != 0) {
        if (*(s32 *)((s8 *)object + 0x2C) == object && *(s32 *)((s8 *)object + 0x28) == (s32)D_004A2FA8) {
            object = 0;
        } else {
            object = 0x212;
        }
        result = object;
    }
    return result;
}
