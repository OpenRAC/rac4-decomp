#include "pal/texture_bank.h"

extern u64 D_L07_002663E0[];
u8 D_L07_0021EA00[8] = PAL_TEXTURE_INDEX_INITIALIZER;

#define PAL_TEXTURE_REGISTERS D_L07_002663E0
#define PAL_TEXTURE_INDICES D_L07_0021EA00

void func_L07_00514B90(s32 id, s32 which)
{
#include "pal/texture_bank_body.inc"
}
