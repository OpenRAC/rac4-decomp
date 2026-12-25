#include "common.h"

extern char D_003AB7A0[];
s32 D_002223B0 = 0;
s32 D_002223B8[2] = {0};
extern char D_00223D38[8];

/* Return the data and its byte count for a supported selector. */
void *func_L01_004E04C8(void *arg0, s32 selector, s32 *size_out)
{
    switch (selector) {
    case 14:
        *size_out = 28;
        return D_003AB7A0;
    case 13:
        *size_out = 4;
        return &D_002223B0;
    case 15:
        *size_out = 16;
        return D_00223D38;
    case 20:
        *size_out = 8;
        return D_002223B8;
    default:
        return 0;
    }
}
