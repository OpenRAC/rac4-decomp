#include "common.h"

extern s32 D_00265BE0[];
extern s32 D_00221444;
__asm__(".extern D_00221444, 16");
extern void func_004DD548(s32 *, s32);

/* Builds the shapes of a moby's shadow in the scratchpad and returns them, or null when there are none. */
s32 *func_0046C690(u8 *moby) {
    s32 *shapes = (s32 *)0x70002000;

    if (moby == 0 || *(u8 **)(moby + 0x24) == 0 || (*(u8 **)(moby + 0x24))[0xF] == 0) {
        return 0;
    }
    D_00265BE0[0] = (s32)moby;
    D_00221444 = 1;
    D_00265BE0[1] = 0x1000;
    func_004DD548(shapes, 0x2000);
    return *shapes ? shapes : 0;
}
