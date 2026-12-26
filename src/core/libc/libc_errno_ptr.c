/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_impure_ptr;

/* Returns the C library's reentrancy structure pointer, which is also the address of its error
   number (the first member). */
s32 libc_errno_ptr(void) {
    return libc_impure_ptr;
}
