/* cflags: -fno-opt-stack @divpad */
#include "common.h"
#include "names/pal/resident_data.h"

typedef struct Type1 {
    f32 f0;
    f32 f4;
    f32 f8;
    s16 fC;
    s16 fE;
    s16 f10;
    s8 f12;
    s8 f13;
    s8 f14;
    s8 f15;
} Type1;

extern void *(*voice_alloc[])(u32 count, u32 bytes);

/* Allocates a 0x18-byte state block into *out and seeds it; returns 0, or 1 on failure. */
s32 func_0014DED8__pal(Type1 **out, s16 count, f32 rate)
{
    Type1 *obj;

    if (out == 0) {
        return 1;
    }
    *out = 0;
    obj = voice_alloc[0](1, 0x18);
    if (obj == 0) {
        return 1;
    }
    *out = obj;
    obj->f0 = 5059644.0f;
    obj->f4 = 15636450.0f;
    obj->f8 = rate * 0.001f / count;
    obj->f12 = -2;
    obj->f10 = 0;
    obj->f13 = 0;
    obj->f14 = 0;
    obj->f15 = 0;
    obj->fE = 0;
    return 0;
}
