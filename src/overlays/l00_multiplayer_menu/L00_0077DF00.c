#include "common.h"

extern u8 D_004C1FB8[];
extern void func_01EF03CC(u8 *);

/* Restores the method table D_004C1FB8 at +0x1041C and runs the base destructor. */
void func_L00_0077DF00(u8 *self) {
    *(u32 *)(self + 0x1041C) = (u32)D_004C1FB8;
    func_01EF03CC(self);
}
