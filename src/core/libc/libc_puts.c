#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 libc_puts_r(s32, s32);
extern s32 libc_impure_ptr_view[];
#define D_00163E74 (D_00163E74_[0])

/* Writes the string and a newline to standard output. */
void libc_puts(s32 string) {
    libc_puts_r(libc_impure_ptr, string);
}
