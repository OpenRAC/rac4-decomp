/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    u8 pad00[0xC];
    s32 length;
    const u8 *bytes;
} Buffer;

extern s32 func_0011A2DC(const void *, const void *, u32);

/* Orders two object pointers by encoding length, then by bytes. */
s32 func_L00_0051CB20(const Buffer **left, const Buffer **right)
{
    const Buffer *left_obj = *left;
    const Buffer *right_obj = *right;
    s32 difference = left_obj->length - right_obj->length;

    if (difference == 0) {
        difference = func_0011A2DC(left_obj->bytes, right_obj->bytes, left_obj->length);
    }
    return difference;
}
