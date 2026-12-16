/* cflags: @ee29 -O2 -G16 */
#include "common.h"

extern u8 D_L01_003ABFE8[28];
extern s32 D_L01_002227B8;
extern u8 D_L01_00223E90[16];
extern u8 D_L01_002227C0[8];

void *func_L01_00506E00(void *object, s32 kind, s32 *size)
{
    switch (kind) {
    case 14:
        *size = sizeof(D_L01_003ABFE8);
        return &D_L01_003ABFE8;
    case 13:
        *size = sizeof(D_L01_002227B8);
        return &D_L01_002227B8;
    case 15:
        *size = sizeof(D_L01_00223E90);
        return &D_L01_00223E90;
    case 20:
        *size = sizeof(D_L01_002227C0);
        return &D_L01_002227C0;
    default:
        return NULL;
    }
}
