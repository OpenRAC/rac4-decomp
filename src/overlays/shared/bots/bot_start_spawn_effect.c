/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

extern s32 func_00550790(void *, void *, void *, void *, void *, s32, s32);
extern u8 D_00222B20[];

/* Registers an entry through func_00550790 with the moby position and rotation and pvars +0x5F0,
   then sets the pvar timer at +0x60E to 120. */
void bot_start_spawn_effect(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0xAC);
    func_00550790(D_00222B20, moby, (u8 *)moby + 0x10, (u8 *)moby + 0xF0, pvars + 0x5F0, 1, 0);
    *(s16 *)(pvars + 0x60E) = 0x78;
}
