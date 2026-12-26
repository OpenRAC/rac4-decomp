/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_errno[];

s32 libc_glue_lseek(s32, s32, s32);

/* Moves the position of a descriptor through the system layer; on failure (-1) stores the error
   number, if one was set, through error_out. Returns the system call's result. */
s32 libc_lseek_r(s32 *error_out, s32 fd, s32 offset, s32 whence) {
    s32 result;

    libc_errno[0] = 0;
    result = libc_glue_lseek(fd, offset, whence);
    if (result == -1) {
        if (libc_errno[0] != 0) {
            *error_out = libc_errno[0];
        }
    }
    return result;
}
