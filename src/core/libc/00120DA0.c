/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_impure_ptr_view[];

void libc_malloc_lock(s32);
s32 func_00125B30(s32, s32, s32);
void libc_malloc_unlock(s32);

// Returns the result of func_00125B30, run while the global is held.
s32 func_00120DA0(s32 a, s32 b) {
    s32 result;

    libc_malloc_lock(libc_impure_ptr_view[0]);
    result = func_00125B30(libc_impure_ptr_view[0], a, b);
    libc_malloc_unlock(libc_impure_ptr_view[0]);
    return result;
}
