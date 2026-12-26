/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

void libc_mallinfo_r(s32, s32);

extern s32 libc_impure_ptr_view[];

// Calls `libc_mallinfo_r` with arg0 and the global, then returns arg0.
s32 libc_mallinfo(s32 arg0) {
    libc_mallinfo_r(arg0, libc_impure_ptr_view[0]);
    return arg0;
}
