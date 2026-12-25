/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_errno[];

u32 func_00127298(s32);

/* Grows the heap through the system layer; on failure (-1) stores the error number, if one was
   set, through error_out. Returns the system call's result. */
u32 libc_sbrk_r(u32 *error_out, s32 increment) {
    u32 result;

    libc_errno[0] = 0;
    result = func_00127298(increment);
    if (result == 0xFFFFFFFFU) {
        if (libc_errno[0] != 0) {
            *error_out = libc_errno[0];
        }
    }
    return result;
}
