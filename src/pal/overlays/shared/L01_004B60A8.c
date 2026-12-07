/* cflags: @ee29-01 -O2 -G16 -Wa,-G16 */
#include "common.h"

extern u8 D_L01_00221F70[8];
extern u8 D_L01_003AADB8[28];
extern u8 D_L01_00221F58[4];
extern u8 D_L01_00221F60[16];

/* Return the selected dispatch table and its byte size. */
void *func_L01_004B60A8(void *unused, s32 selector, s32 *size)
{
    switch (selector) {
    case 0x14:
        *size = sizeof(D_L01_00221F70);
        return D_L01_00221F70;
    case 0xE:
        *size = sizeof(D_L01_003AADB8);
        return D_L01_003AADB8;
    case 0xD:
        *size = sizeof(D_L01_00221F58);
        return D_L01_00221F58;
    case 0xF:
        *size = sizeof(D_L01_00221F60);
        return D_L01_00221F60;
    default:
        return NULL;
    }
}
