#include "common.h"

extern char D_003AB7A0[];
s32 D_002223B0 = 0;
s32 D_002223B8[2] = {0};
extern char D_00223D38[8];

/* Return the data and its byte count for a supported selector. */
void *func_L01_004E04C8(void *arg0, s32 arg1, s32 *arg2)
{
    switch (arg1) {
    case 14:
        *arg2 = 28;
        return D_003AB7A0;
    case 13:
        *arg2 = 4;
        return &D_002223B0;
    case 15:
        *arg2 = 16;
        return D_00223D38;
    case 20:
        *arg2 = 8;
        return D_002223B8;
    default:
        return 0;
    }
}
