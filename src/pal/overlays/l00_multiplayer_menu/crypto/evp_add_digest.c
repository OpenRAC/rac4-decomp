/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

extern s32 func_L00_00541348(void *object);
extern s32 func_L00_00541350(void *object);
extern s32 func_L00_0051CE10(u32 index);
extern s32 func_L00_0051CEC8(u32 index);
extern s32 func_L00_0051C790(s32 key, s32 flags, s32 value);

/* Registers a digest under its names and, when its signature type differs, adds that type's
   names as aliases. */
s32 evp_add_digest(void *object)
{
    u32 first = func_L00_00541348(object);
    s32 key = func_L00_0051CE10(first);
    s32 result;
    u32 second;

    if (!func_L00_0051C790(key, 1, (s32)object)) {
        return 0;
    }
    result = func_L00_0051C790(func_L00_0051CEC8(first), 1, (s32)object);
    if (result == 0) {
        return 0;
    }
    second = func_L00_00541350(object);
    if (first != second && second != 0) {
        if (!func_L00_0051C790(func_L00_0051CE10(second), 0x8001, key)) {
            return 0;
        }
        result = func_L00_0051C790(func_L00_0051CEC8(second), 0x8001, key);
    }
    return result;
}
