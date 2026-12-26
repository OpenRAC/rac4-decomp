#include "common.h"

#include "vu0.h"
#include "names/levels.h"

extern f32 func_L00_005E7830(f32);
extern vu0_q func_L00_005EC538(vu0_q, vu0_q, s32, f32);
extern void moby_orient_record_to_dir(void *, void *);

/* Blends between the two directions in pvars by the progress at +0x54, orients the record with
   the result, advances the progress and flags it when it passes 0.9 and when it reaches 1. */
void moby_blend_direction_update(void *moby) {
    void *vars;
    vu0_q from;
    vu0_q to;
    vu0_q blended;

    vars = *(void **)((u8 *)moby + 0xAC);
    from = *(vu0_q *)((u8 *)vars + 0x10);
    to = *(vu0_q *)((u8 *)vars + 0x20);
    blended = func_L00_005EC538(from, to, 0, func_L00_005E7830(*(f32 *)((u8 *)vars + 0x54)));
    *(vu0_q *)((u8 *)vars + 0x30) = blended;
    *(f32 *)((u8 *)vars + 0x54) = *(f32 *)((u8 *)vars + 0x54) + *(f32 *)((u8 *)vars + 0x58);
    moby_orient_record_to_dir(moby, (u8 *)vars + 0x30);
    if (*(f32 *)((u8 *)vars + 0x54) > 0.9f) {
        *(s32 *)((u8 *)vars + 0x50) = 1;
    } else {
        *(s32 *)((u8 *)vars + 0x50) = 0;
    }
    if (*(f32 *)((u8 *)vars + 0x54) >= 1.0f) {
        *(f32 *)((u8 *)vars + 0x54) = 1.0f;
        *(s16 *)((u8 *)vars + 0x4C) = 1;
    }
}
