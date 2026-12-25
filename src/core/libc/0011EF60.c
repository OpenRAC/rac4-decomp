/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_impure_ptr_view[];

void libc_malloc_lock(s32);
s32 func_00124F98(s32, s32);
void libc_malloc_unlock(s32);

// Returns the result of func_00124F98, run while the global is held.
s32 func_0011EF60(s32 arg0) {
    s32 r;

    libc_malloc_lock(libc_impure_ptr_view[0]);
    r = func_00124F98(libc_impure_ptr_view[0], arg0);
    libc_malloc_unlock(libc_impure_ptr_view[0]);
    return r;
}
