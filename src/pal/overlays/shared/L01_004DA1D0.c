/* cflags: @ee29-01 -O2 -G16 -Wa,-G16 */
#include "common.h"

extern u8 D_L01_003AB580[40];
extern u8 D_L01_002222C8[8];
extern u8 D_L01_002222D0[12];

/* Return the selected dispatch table and its byte size. */
void *func_L01_004DA1D0(void *unused, s32 selector, s32 *size)
{
    switch (selector) {
    case 0xC:
        *size = sizeof(D_L01_003AB580);
        return D_L01_003AB580;
    case 0x14:
        *size = sizeof(D_L01_002222C8);
        return D_L01_002222C8;
    case 0x13:
        *size = sizeof(D_L01_002222D0);
        return D_L01_002222D0;
    default:
        return NULL;
    }
}
