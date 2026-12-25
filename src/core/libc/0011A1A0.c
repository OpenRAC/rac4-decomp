/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

extern s32 libc_impure_ptr;

/* Returns the C library's reentrancy structure pointer, which is also the address of its error
   number (the first member). */
s32 func_0011A1A0(void) {
    return libc_impure_ptr;
}
