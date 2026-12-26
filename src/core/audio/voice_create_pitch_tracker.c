/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 *(*voice_alloc[])(s32, s32);

// Allocates an 8-byte object through the allocator hook and stores it in *arg0.
s32 voice_create_pitch_tracker(s32 **arg0) {
    s32 *p;
    p = voice_alloc[0](1, 8);
    *arg0 = p;
    if (p == 0) {
        return 1;
    }
    *(f32 *)p = 100.0f;
    (*arg0)[1] = 0;
    return 0;
}
