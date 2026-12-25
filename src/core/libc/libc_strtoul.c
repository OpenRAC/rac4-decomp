#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 libc_strtoul_r(s32, s32, s32, s32);
extern s32 libc_impure_ptr_view[];
#define D_00163E74 (D_00163E74_[0])

/* Parses an unsigned integer from a string with libc_strtoul_r, using the global C library
   reentrancy structure. */
void libc_strtoul(s32 str, s32 end_ptr, s32 base) {
    libc_strtoul_r(libc_impure_ptr, str, end_ptr, base);
}
