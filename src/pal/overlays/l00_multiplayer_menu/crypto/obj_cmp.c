/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0xC];
    s32 length;
    const u8 *bytes;
} Buffer;

extern s32 libc_memcmp(const void *, const void *, u32);

/* Orders two object pointers by encoding length, then by bytes. */
s32 obj_cmp(const Buffer **left, const Buffer **right)
{
    const Buffer *left_obj = *left;
    const Buffer *right_obj = *right;
    s32 difference = left_obj->length - right_obj->length;

    if (difference == 0) {
        difference = libc_memcmp(left_obj->bytes, right_obj->bytes, left_obj->length);
    }
    return difference;
}
