#include "pal/texture_bank.h"

extern u64 D_L41_00248620[];
u8 D_L41_0021EA00[8] = PAL_TEXTURE_INDEX_INITIALIZER;

#define PAL_TEXTURE_REGISTERS D_L41_00248620
#define PAL_TEXTURE_INDICES D_L41_0021EA00

void func_L41_004EA0A0(s32 id, s32 which)
{
#include "pal/texture_bank_body.inc"
}
