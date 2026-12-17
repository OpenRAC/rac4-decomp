#ifndef OBJECT_EFFECT_H
#define OBJECT_EFFECT_H

#include "pal/effect_0041B550.h"

s32 func_0041B500(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);

extern s16 D_00171B50[];

/* Each copy defines OBJECT_EFFECT_QUAD (its PalEffectQuad) and OBJECT_EFFECT_MODE
   (its mode word) before including this header. */

extern void func_0042ED30(void *);
extern void func_0046BDD0(void *);
extern void func_00473A88(u8 *, u8, s32);

static inline void startObjectEffect(u8 *moby)
{
    func_0042ED30(moby);
    func_0041B500(*(PalEffectQuad *)(moby + 0x10),
                  0, 20, 20, 20, 30, 10, 4, 0.75f, 0.0f, D_00171B50[0] / 5.0f, 5.0f,
                  0, 1, 0, 0, 1, 0, 0x88800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                  OBJECT_EFFECT_QUAD);
}

static inline void finishObjectEffect(u8 *moby)
{
    *(s32 *)(moby + 0x98) = 0;
    if (OBJECT_EFFECT_MODE != 1) {
        func_0046BDD0(moby);
    } else {
        func_00473A88(moby, 17, -1);
    }
}

#endif
