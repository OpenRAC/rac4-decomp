/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

extern u8 D_00170CD8[];
extern u8 D_0016FF60[];
extern void func_01F051D8(void *);
extern void func_01EF3748(void *);

/* Destructor: resets the virtual table and frees the object when bit 0 of flag is set. */
void func_01F04F64(u8 *self, s32 flag)
{
    *(u32 *)(self + 0xB0) = (u32)D_00170CD8;
    func_01F051D8(self);
    *(u32 *)(self + 0xB0) = (u32)D_0016FF60;
    if (flag & 1) {
        func_01EF3748(self);
    }
}
