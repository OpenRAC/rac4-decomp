/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 *(*voice_alloc[])(s32, s32);

/* Allocates a 12-byte sample ring of arg0 samples and returns it through arg1; returns 1 when
   the first allocation fails. */
s32 voice_create_sample_ring(s32 capacity, void **out) {
    s32 *ring;

    ring = voice_alloc[0](1, 0xC);
    if (ring != NULL) {
        *out = ring;
        ring[0] = capacity;
        ring[1] = 0;
        ring[2] = (s32)voice_alloc[0](capacity, 4);
        return 0;
    }
    return 1;
}
