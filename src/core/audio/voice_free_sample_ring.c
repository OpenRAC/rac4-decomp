/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void (*voice_free_memory_view[])(s32);

// Releases the object's child and then the object itself.
void voice_free_sample_ring(s32 **arg0) {
    s32 *p = *arg0;

    if (p != 0) {
        if (p[2] != 0) {
            voice_free_memory_view[0](p[2]);
            (*arg0)[2] = 0;
        }
        if (*arg0 != 0) {
            voice_free_memory_view[0](*arg0);
            *arg0 = 0;
        }
    }
}
