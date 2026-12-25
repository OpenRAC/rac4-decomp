/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct PalTransformContext PalTransformContext;

typedef struct {
    u8 pad00[0xC];
    s32 (*transform)(PalTransformContext *, s32, u8 *, s32, s32, const u8 *, s32, s32);
} PalTransformMethods;

struct PalTransformContext {
    PalTransformMethods *methods;
};

/* Calls the context method table entry at 0xC with operation 10 and the output and input
   buffers, and returns its result. */
s32 func_L00_00541670(PalTransformContext *context, u8 *output, s32 outputLength, s32 resultSize, const u8 *input, s32 inputLength, s32 flags)
{
    return context->methods->transform(context, 10, output, outputLength, resultSize, input, inputLength, flags);
}

extern u8 D_L00_004A31B0[];

/* Returns the address of a static table. */
void *func_L00_005416C0(void)
{
    return D_L00_004A31B0;
}
