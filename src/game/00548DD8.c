/* cflags: -mno-split-addresses */
#include "common.h"

extern s16 func_00547D58(s32, s32);

s32 func_00548DD8(s32 arg0, s32 arg1) {
    return func_00547D58(arg0, arg1) > 0;
}
