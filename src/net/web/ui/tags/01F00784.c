/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

extern u8 D_00170A08[];
extern u8 D_0016FF60[];
extern void func_01F00574(void *);
extern void func_01EF3748(void *);

/* Destructor: sets the virtual table, releases the table buffers and frees the object when bit 0
   of flag is set. */
void func_01F00784(u8 *self, s32 flag)
{
    *(u32 *)(self + 0xB0) = (u32)D_00170A08;
    func_01F00574(self);
    *(u32 *)(self + 0xB0) = (u32)D_0016FF60;
    if (flag & 1) {
        func_01EF3748(self);
    }
}
