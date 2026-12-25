/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

s32 func_01EE50D4(void **);
void func_01EE9E54(void *, s32);
s32 func_01F070D0();
extern s32 D_0016FC48[];

/* Destroys a secure connection, and frees it when bit 0 of `flags` is set. */
void func_01EE51CC(void **connection, s32 flags) {
    *connection = D_0016FC48;
    func_01F070D0();
    func_01EE9E54(connection, 0);
    if (flags & 1) {
        func_01EE50D4(connection);
    }
}
