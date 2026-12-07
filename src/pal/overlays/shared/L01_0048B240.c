#include "common.h"

s32 D_L01_00221C20 = 0;
s32 D_L01_00221C28 = 0;
extern s32 D_L01_003AA310[];
extern s32 D_L01_00223DA0;

/* Returns the data block for the given type and writes its size to *size; 0 for an unknown type. */
s32 *func_L01_0048B240(s32 a0, s32 type, s32 *size) {
    switch (type) {
    case 0:
        *size = 4;
        return &D_L01_00221C20;
    case 0xB:
        *size = 0x10;
        return &D_L01_00221C28;
    case 0xE:
        *size = 0x1C;
        return D_L01_003AA310;
    case 0xF:
        *size = 0x10;
        return &D_L01_00223DA0;
    }
    return 0;
}
