/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 libc_memmove(s32, s32);

/* Calls `libc_memmove` with the two arguments swapped. */
void libc_bcopy(s32 arg0, s32 arg1) {
    libc_memmove(arg1, arg0);
}
