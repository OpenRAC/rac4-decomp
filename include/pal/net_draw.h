#ifndef RAC4_PAL_NET_DRAW_H
#define RAC4_PAL_NET_DRAW_H

#include "common.h"

/* The order of integer vs. floating-point arguments is inferred from the panel draw calls. */
typedef struct NetDraw NetDraw;
typedef struct NetDrawOps {
    char pad0[0xC];
    void (*fC)(NetDraw *, void *, f32, f32, s32, const char *, f32, f32, f32, f32);
    void (*f10)(NetDraw *, void *, u32, const char *, u32, s32, s32, const char *, f32, f32);
    char pad14[0x30];
    void (*f44)(NetDraw *, void *, f32, f32, f32, f32, s32, s32,
                f32, s32, s32, s32, s32);
} NetDrawOps;
struct NetDraw { NetDrawOps *ops; };

#endif
