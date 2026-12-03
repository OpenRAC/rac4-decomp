/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

extern void func_01EF382C();
extern void func_01EFB8A8(void *, s32, s32, s32);
extern s32 D_001705B8[];

/* Stores the D_001705B8 record into arg0 at 0xB0, then runs func_01EFB8A8 unless arg4 is set. */
void func_01EFB828(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_01EF382C(arg0, arg1, arg3);
    *(s32 **)((u8 *)arg0 + 0xB0) = D_001705B8;
    if (arg4 == 0) {
        func_01EFB8A8(arg0, arg1, arg2, arg3);
    }
}
