/* cflags: -mno-split-addresses */
#include "common.h"

extern s32 func_00146390(void *, u32, u64, s32, s32);

s32 func_004F1BF0(void *object, u32 index, u64 arg2, s32 arg3, s32 arg4) {
    func_00146390(object, index, arg2, arg3, arg4);
    return 1;
}
