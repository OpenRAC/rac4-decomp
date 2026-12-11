#include "pal/texture_bank.h"

extern u64 D_L15_002665E0[];
u8 D_L15_0021EA40[8] = PAL_TEXTURE_INDEX_INITIALIZER;

#define PAL_TEXTURE_REGISTERS D_L15_002665E0
#define PAL_TEXTURE_INDICES D_L15_0021EA40

void func_L15_005486E8(s32 id, s32 which)
{
#include "pal/texture_bank_body.inc"
}
