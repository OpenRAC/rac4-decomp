/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 *(*voice_alloc_view[])(s32, s32);

void voice_clear_memory(void *, s32, s32);

// Allocates a 0x30-byte record and clears its two 16-byte halves.
s32 voice_create_attack_tracker(s32 **arg0) {
    s32 *p = voice_alloc_view[0](1, 0x30);

    *arg0 = p;
    if (p == 0) {
        return 1;
    }
    p[0xB] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    voice_clear_memory(p, 0, 0x10);
    voice_clear_memory((s32 *)((u8 *)p + 0x10), 0, 0x10);
    return 0;
}
