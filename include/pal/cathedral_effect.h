#ifndef PAL_CATHEDRAL_EFFECT_H
#define PAL_CATHEDRAL_EFFECT_H

#include "vu0.h"

/* Partial state used by the timed interpolation and effect spawn routines. */
typedef struct {
    u8 pad000[0x450];
    void *f450;
    f32 f454;
    f32 f458;
    f32 f45C;
    f32 f460;
    f32 f464;
    f32 f468;
    s16 f46C;
} CathedralEffectState;

typedef struct {
    u8 pad00[0xAC];
    CathedralEffectState *fAC;
} CathedralEffectObject;

#endif
