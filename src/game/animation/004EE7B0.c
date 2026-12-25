#include "common.h"

extern u8 D_003D3040[];

extern void func_004EE6E8(u8 *, s32);

/* Destructor: installs this class's method table, then runs the base destructor. */
void func_004EE7B0(void *self, s32 flags)
{
    *(void **)((u8 *)self + 4) = D_003D3040;
    func_004EE6E8(self, flags);
}
