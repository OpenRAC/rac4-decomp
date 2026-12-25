/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_impure_ptr_view[];

void libc_malloc_lock(s32);
s32 libc_calloc_r(s32, s32, s32);
void libc_malloc_unlock(s32);

/* Calls the reentrant allocator with a count and a size while holding the heap lock and returns
   the result. */
s32 func_0011EC90(s32 count, s32 size) {
    s32 result;

    libc_malloc_lock(libc_impure_ptr_view[0]);
    result = libc_calloc_r(libc_impure_ptr_view[0], count, size);
    libc_malloc_unlock(libc_impure_ptr_view[0]);
    return result;
}
