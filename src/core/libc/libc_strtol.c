#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

long libc_strtol_r(s32, s32, s32, s32);
extern s32 libc_impure_ptr_view[];
#define D_00163E74 (D_00163E74_[0])

/* Parses a signed integer from a string with libc_strtol_r, using the global C library
   reentrancy structure. */
long libc_strtol(s32 str, s32 end_ptr, s32 base) {
    return libc_strtol_r(libc_impure_ptr, str, end_ptr, base);
}
