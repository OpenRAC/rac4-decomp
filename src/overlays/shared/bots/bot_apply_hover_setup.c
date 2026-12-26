/* cflags: -ffast-math */
#include "common.h"
#include "names/levels.h"

extern s32 moby_set_anim_mask_bit(void *, s32, s32);
extern u8 func_004887D8(s32, s32);

typedef struct T2 { char _p0[0x348]; f32 f348; char _p34C[0x614 - 0x34C]; u8 f614; } T2;
typedef struct T1 { char _p0[0xAC]; T2 *pvars; } T1;

/* Switches items 1 and 3 of the moby on or off from the pvar flag at +0x614; while the flag is
   set, keeps the pvar value at +0x348 at 15 or more and calls func_004887D8. */
void bot_apply_hover_setup(T1 *moby) {
    T2 *pvars = moby->pvars;
    moby_set_anim_mask_bit(moby, 1, pvars->f614 == 0);
    moby_set_anim_mask_bit(moby, 3, pvars->f614 == 0);
    if (pvars->f614 != 0) {
        pvars->f348 = (pvars->f348 < 15.0f) ? 15.0f : pvars->f348;
        func_004887D8((s32)moby, 0);
    }
}
