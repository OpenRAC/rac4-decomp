/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/levels.h"
extern void func_0053C1C8(void *, s32, s32);
extern void func_004C73F0(void *, s32, s32);
extern void func_004C75C0(void *);
/* Initializes the vars, creates the rings for the target's mode and count, sets their scale and
   enters state 1. */
void ring_target_init(void *moby)
{
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    *(u16 *)((u8 *)moby + 0x34) |= 1;
    *(s32 *)(vars + 0x54) = 1;
    *(f32 *)(vars + 0x50) = 1.0f;
    if (*(u8 *)(vars + 0xEC))
        *(u8 *)(vars + 0xED) = 0;
    func_004C73F0(moby, *(u8 *)(vars + 0xEC), *(u8 *)(vars + 0xED));
    func_004C75C0(moby);
    func_0053C1C8(moby, 1, -1);
}
