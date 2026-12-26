/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 *libc_errno_ptr();

/* Stub that sets errno to 5 (I/O error) and returns -1. */
s32 libc_glue_open(void) {
    *libc_errno_ptr() = 5;
    return -1;
}
