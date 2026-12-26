/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"
extern void func_00474368(void *, s32, s32);
extern void ring_target_create_rings(void *, s32, s32);
extern void ring_target_init_route(void *);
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
    ring_target_create_rings(moby, *(u8 *)(vars + 0xEC), *(u8 *)(vars + 0xED));
    ring_target_init_route(moby);
    func_00474368(moby, 1, -1);
}
