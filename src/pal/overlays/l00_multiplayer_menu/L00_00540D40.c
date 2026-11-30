/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct PalBlockContext PalBlockContext;

typedef struct {
    u8 pad00[0x14];
    void (*process)(PalBlockContext *, s32, u8 *, s32);
} PalBlockMethods;

struct PalBlockContext {
    PalBlockMethods *methods;
};

void func_L00_00540D40(PalBlockContext *context, s32 source, u8 *output, s32 length)
{
    context->methods->process(context, source, output, length);
}
