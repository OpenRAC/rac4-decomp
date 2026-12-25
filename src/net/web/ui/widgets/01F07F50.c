/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

void func_0015DB88(void **);
void func_01F07D64(void **, s32);
extern s32 D_00170F10[];

/* Destructor: sets the virtual table D_00170F10 and frees the object when bit 0 of flag is set. */
void func_01F07F50(void **self, s32 flag) {
    *self = D_00170F10;
    func_01F07D64(self, 0);
    if (flag & 1) {
        func_0015DB88(self);
    }
}
