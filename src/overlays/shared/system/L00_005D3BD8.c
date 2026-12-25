#include "common.h"

extern void func_00453630(void *, s32);
extern s32 D_0023FF00[];
extern s32 D_00222558;
extern s32 D_0022255C;
extern s32 D_00222560;
extern s32 D_00222564;
extern u8 D_00275EC0[];

/* Reserves a 128 KB region at the allocation position, records its address and clears the
   related counters and table. */
void func_L00_005D3BD8(s32 *arena_pos) {
    D_0023FF00[40] = *arena_pos;
    D_00222558 = *arena_pos;
    *arena_pos += 0x20000;
    D_00222560 = -1;
    D_0022255C = 0;
    D_00222564 = 0;
    func_00453630(D_00275EC0, 0x200);
}
