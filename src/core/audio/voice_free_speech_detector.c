/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void (*voice_free_memory_view[])(s32);

// Frees the object held by the pointer, clears it and returns 0.
s32 voice_free_speech_detector(s32 *arg0) {
    if (*arg0 != 0) {
        voice_free_memory_view[0](*arg0);
        *arg0 = 0;
    }
    return 0;
}
