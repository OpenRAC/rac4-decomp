#ifndef PAL_MOBY_COLOR_VARS_H
#define PAL_MOBY_COLOR_VARS_H

#include "common.h"

typedef struct {
    s32 f00;
    void *reference;
    f32 *f08;
    s32 mode;
    f32 *f10;
    f32 *f14;
    u32 tint;
    u32 secondaryTint;
    u32 activeTint;
} PalMobyColorVars;

static inline void pal_init_moby_color_vars(PalMobyColorVars *vars,
    f32 *f14, f32 *f10, s32 mode, void *const *reference, const u32 *tint,
    const u32 *secondaryTint, f32 *f08)
{
    vars->f14 = f14;
    vars->f10 = f10;
    vars->mode = mode;
    vars->reference = *reference;
    vars->tint = *tint;
    vars->secondaryTint = *secondaryTint;
    vars->f08 = f08;
    vars->f00 = 0;
    vars->activeTint = *tint;
}

#endif
