/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    u8 pad00[0xC];
    s32 length;
    const u8 *bytes;
} Buffer;

extern s32 func_0011A2DC(const void *, const void *, u32);

s32 func_L00_0051D020(const Buffer **left, const Buffer **right)
{
    const Buffer *a = *left;
    const Buffer *b = *right;
    s32 difference = a->length - b->length;

    if (difference == 0) {
        difference = func_0011A2DC(a->bytes, b->bytes, a->length);
    }
    return difference;
}
