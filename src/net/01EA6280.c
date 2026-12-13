/* cflags: -mno-split-addresses */
#include "common.h"

typedef s32 (*Handler)();

extern s32 func_01EAA7B8(u32, u32, s32);

s32 func_01EA6280(u32 index, u32 row, Handler handler) {
    return (func_01EAA7B8(index, row, (s32)handler) == 0) ? 0 : 0x1E;
}
