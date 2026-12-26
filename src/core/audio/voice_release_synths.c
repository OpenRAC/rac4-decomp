/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void voice_free_synth(s32 *arg0);
extern void (*voice_free_memory_view[])(s32);

/* Releases the three synthesis states behind the arguments and frees them. */
s32 voice_release_synths(u32 **first, u32 **second, u32 **third) {
    u32 *p0;
    u32 *p1;
    u32 *p2;
    u32 *q;

    p0 = *third;
    p2 = *first;
    p1 = *second;
    if (p0 != 0) {
        voice_free_synth((s32 *)p0);
        voice_free_memory_view[0]((s32)p0);
    }
    if (p1 != 0) {
        voice_free_synth((s32 *)p1);
        voice_free_memory_view[0]((s32)p1);
    }
    if (p2 != 0) {
        voice_free_synth((s32 *)p2);
        q = (u32 *)p2[1];
        if (q != 0) {
            voice_free_memory_view[0]((s32)q);
            p2[1] = 0;
        }
        voice_free_memory_view[0]((s32)p2);
    }
    return 0;
}
