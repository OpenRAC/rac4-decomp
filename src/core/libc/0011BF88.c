/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/resident_data.h"

extern s32 libc_errno[];

s32 func_00127288(s32);

/* Closes a descriptor through the system layer; on failure (-1) stores the error number, if one
   was set, through error_out. Returns the system call's result. */
s32 func_0011BF88(s32 *error_out, s32 fd) {
    s32 result;

    libc_errno[0] = 0;
    result = func_00127288(fd);
    if (result == -1) {
        if (libc_errno[0] != 0) {
            *error_out = libc_errno[0];
        }
    }
    return result;
}
