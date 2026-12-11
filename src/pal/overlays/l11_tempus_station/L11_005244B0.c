#include "pal/texture_bank.h"

extern u64 D_L11_002664E0[];
u8 D_L11_0021EA00[8] = PAL_TEXTURE_INDEX_INITIALIZER;

#define PAL_TEXTURE_REGISTERS D_L11_002664E0
#define PAL_TEXTURE_INDICES D_L11_0021EA00

void func_L11_005244B0(s32 id, s32 which)
{
#include "pal/texture_bank_body.inc"
}
