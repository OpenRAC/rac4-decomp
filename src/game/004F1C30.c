/* cflags: -mno-split-addresses */
#include "common.h"

extern void func_004F0FB8(void *, s32);

void func_004F1C30(u8 *object, s32 n) {
    func_004F0FB8(object + 0x48, n);
}
