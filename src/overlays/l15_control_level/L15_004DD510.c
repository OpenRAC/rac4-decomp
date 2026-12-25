#include "common.h"

/* Writes the 16-bit value and the float into the moby's pvars at +0x300 and +0x30C, sets +0x208
   to -10 and clears +0x32C and +0x302. */
void func_L15_004DD510(u8 *moby, u16 value, f32 amount)
{
    u8 *pvars = *(u8 **)(moby + 0xAC);
    *(u16 *)(pvars + 0x300) = value;
    *(f32 *)(pvars + 0x30C) = amount;
    *(f32 *)(pvars + 0x208) = -10.0f;
    *(s32 *)(pvars + 0x32C) = 0;
    *(u16 *)(pvars + 0x302) = 0;
}
