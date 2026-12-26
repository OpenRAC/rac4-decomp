/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 *(*voice_alloc_view[])(s32, s32);

/* Allocates the histogram record and its 33-bin array and clears the fields; returns 1 on
   failure. */
s32 voice_create_histogram(s32 **out) {
    s32 *histogram;
    s32 *bins;

    if (out == 0) {
        return 1;
    }
    *out = 0;
    histogram = voice_alloc_view[0](1, 0xC);
    if (histogram == 0) {
        return 1;
    }
    *out = histogram;
    bins = voice_alloc_view[0](0x21, 4);
    histogram[0] = bins;
    if (bins == 0) {
        return 1;
    }
    histogram[1] = 0;
    *(u16 *)((u8 *)histogram + 8) = 0;
    return 0;
}
