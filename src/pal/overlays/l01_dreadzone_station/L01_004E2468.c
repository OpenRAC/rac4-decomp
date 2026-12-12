/* cflags: @ee29 -O2 -G16 */
#include "common.h"

extern u8 D_L01_003AB7A0[28];
extern s32 D_L01_00222460;
extern u8 D_L01_00223E38[16];
extern u8 D_L01_00222468[8];

void *func_L01_004E2468(void *object, s32 kind, s32 *size)
{
    switch (kind) {
    case 14:
        *size = sizeof(D_L01_003AB7A0);
        return &D_L01_003AB7A0;
    case 13:
        *size = sizeof(D_L01_00222460);
        return &D_L01_00222460;
    case 15:
        *size = sizeof(D_L01_00223E38);
        return &D_L01_00223E38;
    case 20:
        *size = sizeof(D_L01_00222468);
        return &D_L01_00222468;
    default:
        return NULL;
    }
}
