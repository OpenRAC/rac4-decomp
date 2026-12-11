#include "pal/texture_bank.h"

extern u64 D_L10_00266760[];
u8 D_L10_0021EA00[8] = PAL_TEXTURE_INDEX_INITIALIZER;

#define PAL_TEXTURE_REGISTERS D_L10_00266760
#define PAL_TEXTURE_INDICES D_L10_0021EA00

void func_L10_00537780(s32 id, s32 which)
{
#include "pal/texture_bank_body.inc"
}
