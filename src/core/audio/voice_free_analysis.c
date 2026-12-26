/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void (*voice_free_memory_view[])(s32);

void voice_free_sample_ring(u8 *);
void func_0014B8F8(s32 *);
void voice_free_pitch_tracker(s32 *);
void voice_free_pitch_history(s32 **);
void voice_free_attack_tracker(s32 *);

// Releases every sub-object of the object and then the object itself.
s32 voice_free_analysis(u8 **arg0) {
    u8 *p = *arg0;

    if (p != 0) {
        voice_free_sample_ring(p);
        func_0014B8F8((s32 *)(p + 0x4));
        voice_free_pitch_tracker((s32 *)(p + 0x10));
        voice_free_pitch_history((s32 **)(p + 0x14));
        voice_free_attack_tracker((s32 *)(p + 0x18));
        if (*(s32 *)(p + 0x48) != 0) {
            voice_free_memory_view[0](*(s32 *)(p + 0x48));
            *(s32 *)(p + 0x48) = 0;
        }
        voice_free_memory_view[0]((s32)p);
    }
    return 0;
}
