/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/resident_data.h"

extern void (*voice_free_memory_view[])(s32);

// Frees the object held by the pointer and clears it.
void func_0014B8F8(s32 *arg0) {
    if (*arg0 != 0) {
        voice_free_memory_view[0](*arg0);
        *arg0 = 0;
    }
}
