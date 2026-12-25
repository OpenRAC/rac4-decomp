/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

extern u8 D_00171088[];
extern u8 D_0016FF60[];
extern void func_01F0BDCC(void *);
extern void func_01EF3748(void *);

/* Destroys a 0xC8-byte widget and frees it when bit 0 of `flags` is set. */
void func_01F0BC60(u8 *widget, s32 flags)
{
    *(u32 *)(widget + 0xB0) = (u32)D_00171088;
    func_01F0BDCC(widget);
    *(u32 *)(widget + 0xB0) = (u32)D_0016FF60;
    if (flags & 1) {
        func_01EF3748(widget);
    }
}
