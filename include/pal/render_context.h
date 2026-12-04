#ifndef RAC4_PAL_RENDER_CONTEXT_H
#define RAC4_PAL_RENDER_CONTEXT_H

#include "common.h"

typedef struct PalDrawContext PalDrawContext;
typedef struct PalDrawParameters PalDrawParameters;

extern PalDrawContext D_00222C28;

void func_004520F8(PalDrawContext *context, void *records, s32 count,
                   const PalDrawParameters *parameters, f32 scale);

#endif
