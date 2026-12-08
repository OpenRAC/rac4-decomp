/* cflags: -mno-split-addresses */
#include "common.h"

extern void func_004F0EC8(void *, s32 *, s32 *, s32 *, s32 *);

void func_004F1C10(u8 *object, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    func_004F0EC8(object + 0x48, arg1, arg2, arg3, arg4);
}
