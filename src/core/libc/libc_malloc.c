/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_impure_ptr_view[];

void libc_malloc_lock(s32);
s32 libc_malloc_r(s32, s32);
void libc_malloc_unlock(s32);

// Returns the result of `libc_malloc_r`, run while the global is held.
s32 libc_malloc(s32 arg0) {
    s32 r;

    libc_malloc_lock(libc_impure_ptr_view[0]);
    r = libc_malloc_r(libc_impure_ptr_view[0], arg0);
    libc_malloc_unlock(libc_impure_ptr_view[0]);
    return r;
}
