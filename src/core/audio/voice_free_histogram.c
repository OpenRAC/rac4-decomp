/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

extern void (*D_0016F744_[])(s32);

/* Frees the histogram bins and record at *histogram and clears the pointer; returns 0, or 1 if there
   was none. */
s32 voice_free_histogram(s32 **histogram) {
    s32 *temp_s0;
    s32 var_v0;

    temp_s0 = *histogram;
    var_v0 = 1;
    if (temp_s0 != NULL) {
        if (temp_s0[0] != 0) {
            D_0016F744_[0](temp_s0[0]);
            temp_s0[0] = 0;
        }
        if (*histogram != NULL) {
            D_0016F744_[0]((s32)*histogram);
            *histogram = NULL;
        }
        var_v0 = 0;
    }
    return var_v0;
}
