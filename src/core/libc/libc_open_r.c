/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_errno[];

s32 libc_glue_open(s32, s32, s32);

/* Opens a file through the system layer; on failure (-1) stores the error number, if one was
   set, through error_out. Returns the system call's result. */
s32 libc_open_r(s32 *error_out, s32 path, s32 flags, s32 mode) {
    s32 result;

    libc_errno[0] = 0;
    result = libc_glue_open(path, flags, mode);
    if (result == -1) {
        if (libc_errno[0] != 0) {
            *error_out = libc_errno[0];
        }
    }
    return result;
}
