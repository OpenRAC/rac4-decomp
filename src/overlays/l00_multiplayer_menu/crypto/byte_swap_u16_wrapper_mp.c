/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_005664D0(s32);

/* Calls func_005664D0 on the low 16 bits of the argument (probably a byte swap). */
void byte_swap_u16_wrapper_mp(s32 arg0) {
    func_005664D0(arg0 & 0xFFFF);
}
