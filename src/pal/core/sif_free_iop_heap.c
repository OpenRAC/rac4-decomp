/* cflags: -O2 -G8 */
#include "common.h"
#include "names/pal/core.h"

s32 sif_free_sys_memory(s32);

// Forwards the incoming value to `sif_free_sys_memory` and returns its result.
s32 sif_free_iop_heap(s32 value)
{
    return sif_free_sys_memory(value);
}
