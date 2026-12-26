#include "common.h"
#include "names/game.h"

extern s32 func_004776D8(void *);

/* Returns 1 when the object must not be taken as an aim target, depending on its class, its
   guber and the player's first weapon slot. */
s32 aim_target_is_excluded(void *hero, void *moby, void *guber)
{
    s32 (*vfn)(void *, s32);

    if (((s16 *)moby)[0x5E] == 0x109D) {
        vfn = (s32 (*)(void *, s32)) ((s32 *)((s32 *)guber)[5])[7];
        if (vfn(guber, -1) != 0) {
            return 1;
        }
    }
    if (func_004776D8(moby) != 0) {
        return 1;
    }
    if (((s16 *)moby)[0x5E] == 0x253A) {
        if (((s32 *)hero)[0x8C6] != 0xD) {
            return 1;
        }
    }
    return 0;
}
