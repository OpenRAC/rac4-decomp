/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

s32 func_0015DB88(s32);
extern s32 D_00170EB0[];

/* Destructor: sets the virtual table D_00170EB0 and frees the object when bit 0 of flag is set. */
void func_01F07D64(void **self, s32 flag) {
    s32 temp_a1;

    temp_a1 = flag & 1;
    *self = D_00170EB0;
    if (temp_a1 != 0) {
        func_0015DB88(self);
    }
}
