#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 libc_localeconv_r(s32);
extern s32 libc_impure_ptr_view[];

/* Calls the reentrant locale query with the library's reentrancy structure. */
void libc_localeconv(void) {
    libc_localeconv_r(libc_impure_ptr_view[0]);
}
