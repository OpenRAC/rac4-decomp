#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 libc_fopen_r(s32, s32, s32);
extern s32 libc_impure_ptr_view[];

/* Opens a file as a stream using the library's reentrancy structure. */
s32 libc_fopen(s32 path, s32 mode_string) {
    return libc_fopen_r(libc_impure_ptr_view[0], path, mode_string);
}
