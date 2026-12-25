/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_impure_ptr_view[];

void libc_malloc_lock(s32);
s32 libc_memalign_r(s32, s32, s32);
void libc_malloc_unlock(s32);

/* Calls a two-argument reentrant heap routine while holding the heap lock and returns its
   result. */
s32 func_0011EF00(s32 arg0, s32 arg1) {
    s32 result;

    libc_malloc_lock(libc_impure_ptr_view[0]);
    result = libc_memalign_r(libc_impure_ptr_view[0], arg0, arg1);
    libc_malloc_unlock(libc_impure_ptr_view[0]);
    return result;
}
