/* cflags: -mno-split-addresses */
#include "common.h"

extern void *func_005005E8(s32 *, s32);

s32 func_004FF910(s32 *arg0, s32 arg1) {
    return func_005005E8(arg0, arg1) != 0;
}
