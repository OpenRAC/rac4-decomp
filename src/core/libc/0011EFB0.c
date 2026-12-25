/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_impure_ptr_view[];

void libc_malloc_lock(s32);
void libc_free_r(s32, s32);
void libc_malloc_unlock(s32);

// Runs `libc_free_r` while the global is held.
void func_0011EFB0(s32 arg0) {
    libc_malloc_lock(libc_impure_ptr_view[0]);
    libc_free_r(libc_impure_ptr_view[0], arg0);
    libc_malloc_unlock(libc_impure_ptr_view[0]);
}
