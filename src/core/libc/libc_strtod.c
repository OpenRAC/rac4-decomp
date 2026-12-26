#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

f64 libc_strtod_r(s32, s32, s32);
extern s32 libc_impure_ptr_view[];
#define D_00163E74 (D_00163E74_[0])

/* Converts the number at the start of a string to a double using the global C library reentrancy
   structure; the second argument receives the end of the number. */
f64 libc_strtod(s32 str, s32 end_ptr) {
    return libc_strtod_r(libc_impure_ptr, str, end_ptr);
}
