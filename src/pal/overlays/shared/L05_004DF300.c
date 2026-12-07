/* cflags: @ee29-01 -O2 -G16 -Wa,-G16 */
#include "common.h"

extern u8 D_L05_003A7030[24];
extern u8 D_L05_003A6F60[208];
extern u8 D_L05_002223B8[8];
extern u8 D_L05_002223A8[12];

/* Return the selected dispatch table and its byte size. */
void *func_L05_004DF300(void *unused, s32 selector, s32 *size)
{
    switch (selector) {
    case 0:
        *size = sizeof(D_L05_003A7030);
        return D_L05_003A7030;
    case 6:
        *size = sizeof(D_L05_003A6F60);
        return D_L05_003A6F60;
    case 0x14:
        *size = sizeof(D_L05_002223B8);
        return D_L05_002223B8;
    case 0x13:
        *size = sizeof(D_L05_002223A8);
        return D_L05_002223A8;
    default:
        return NULL;
    }
}
