/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void (*voice_free_memory_view[])(s32);

// Releases the object and its child object.
s32 voice_free_pitch_history(s32 **arg0) {
    s32 *p = *arg0;

    if (p != 0) {
        if (p[2] != 0) {
            voice_free_memory_view[0](p[2]);
            p[2] = 0;
        }
        voice_free_memory_view[0](p);
    }
    return 0;
}
