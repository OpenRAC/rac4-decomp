/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/resident_data.h"

extern s32 libc_errno[];

s32 func_00127348(s32, s32);

/* Gets the status of a descriptor through the system layer; on failure (-1) stores the error
   number, if one was set, through error_out. Returns the system call's result. */
s32 func_0011BFE0(s32 *error_out, s32 fd, s32 status) {
    s32 result;

    libc_errno[0] = 0;
    result = func_00127348(fd, status);
    if (result == -1) {
        if (libc_errno[0] != 0) {
            *error_out = libc_errno[0];
        }
    }
    return result;
}
