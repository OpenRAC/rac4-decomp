/* cflags: @ee29 -O2 -G16 */
#include "common.h"

extern s32 D_L01_00220F10;
extern u8 D_L01_003A4E30[28];
extern u8 D_L01_00223B28[16];
extern u8 D_L01_00223B38[16];

void *func_L01_003FE4A0(s32 id, s32 kind, s32 *size)
{
    switch (kind) {
    case 14:
        *size = sizeof(D_L01_003A4E30);
        return &D_L01_003A4E30;
    case 15:
        if (id == 501) {
            *size = sizeof(D_L01_00223B28);
            return &D_L01_00223B28;
        }
        if (id == 511) {
            *size = sizeof(D_L01_00223B38);
            return &D_L01_00223B38;
        }
        return NULL;
    case 13:
        *size = sizeof(D_L01_00220F10);
        return &D_L01_00220F10;
    default:
        return NULL;
    }
}
