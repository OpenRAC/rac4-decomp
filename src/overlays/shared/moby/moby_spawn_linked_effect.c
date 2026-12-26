#include "common.h"
#include "names/levels.h"

typedef int u128_t __attribute__((mode(TI)));
extern u8 *func_004F7200(s32 a0, s32 a1);

/* Spawns a child moby of class 6899 at the parent's position, stores the parent and a byte value
   in it, and returns it; returns null for a parent with negative state or when no moby is free. From rac3-decomp's func_L40_003D9CA0, constants adapted. */
u8 *moby_spawn_linked_effect(u8 *parent, s32 index) {
    u8 *moby;
    u8 *vars;
    if (*(s8 *)(parent + 32) < 0) {
        return 0;
    }
    moby = func_004F7200(6899, 128);
    if (moby != 0) {
        vars = *(u8 **)(moby + 172);
        moby[48] = 255;
        moby[32] = 0;
        *(u8 **)(moby + 184) = parent;
        vars[83] = index;
        *(s32 *)(moby + 152) = 0;
        *(u16 *)(moby + 52) |= 0x41;
        *(u128_t *)(moby + 16) = *(u128_t *)(parent + 16);
    }
    return moby;
}
