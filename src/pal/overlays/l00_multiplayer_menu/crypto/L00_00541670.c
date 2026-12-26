/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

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

extern u8 rsa_crypto_method_table[];

/* Returns the address of a static table. */
void *rsa_default_method(void)
{
    return rsa_crypto_method_table;
}
