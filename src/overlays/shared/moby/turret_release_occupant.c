#include "common.h"
#include "names/levels.h"

extern void func_L00_0059B0F0(s32, s32, s32, f32, f32, f32, f32);
extern void func_L00_006C6AA8(void *, void *, void *, s32, s32, s32, s32, s32);
extern void func_L01_00520C50(s32, s32);

/* Clears the turret's pending values, stops what is running for its linked object and, if a hero
   is stored at vars+0x140, restores that hero's state and forgets it. */
void turret_release_occupant(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    void *hero;

    *(s32 *)(vars + 0x268) = 0;
    if (*(s16 *)(vars + 0x270) != 0) {
        *(s16 *)(vars + 0x270) = 0;
        func_L00_0059B0F0(*(s32 *)(vars + 0x27C), 0, 0, 1.11002934f, 0.00499999989f, 0.200000003f, *(f32 *)(vars + 0x268));
    }
    func_L01_00520C50(*(s32 *)(vars + 0x27C), 0);
    hero = *(void **)(vars + 0x140);
    if (hero != NULL) {
        if (*(s32 *)((u8 *)hero + 0x25D4) != 0x14) {
            func_L00_006C6AA8(hero, (u8 *)hero + 0xA0, (u8 *)hero + 0xB0, *(s32 *)((u8 *)hero + 0x25CC), 0, 1, 0, 1);
        }
        *(void **)(vars + 0x140) = NULL;
    }
}
