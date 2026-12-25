/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

s32 func_0015DB88(s32);
extern s32 D_0016FE00[];

/* Destructor: resets the method table and frees the object when bit 0 of `flags` is set. */
void func_01EED5B8(void **object, s32 flags) {
    s32 temp_a1;

    temp_a1 = flags & 1;
    *object = D_0016FE00;
    if (temp_a1 != 0) {
        func_0015DB88(object);
    }
}
