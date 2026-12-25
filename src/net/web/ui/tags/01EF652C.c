/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

extern u8 D_001701A8[];
extern u8 D_0016FF60[];
extern void func_01EF663C(void *);
extern void func_01EF3748(void *);

/* Destructor of a widget class: restores its table, runs its cleanup, then the base one, and
   frees it when bit 0 of the flags is set. */
void func_01EF652C(u8 *widget, s32 flags)
{
    *(u32 *)(widget + 0xB0) = (u32)D_001701A8;
    func_01EF663C(widget);
    *(u32 *)(widget + 0xB0) = (u32)D_0016FF60;
    if (flags & 1) {
        func_01EF3748(widget);
    }
}
