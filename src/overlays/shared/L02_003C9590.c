#include "common.h"

s32 D_L01_00220A68 = 0;
s32 D_L01_00220A70 = 0;
s32 D_L01_00220A78 = 0;
s32 D_L01_00220A88 = 0;

/* Returns the small-data block for the given type and writes its size to *size; 0 for an unknown type. */
s32 *func_L02_003C9590(s32 a0, s32 type, s32 *size) {
    switch (type) {
    case 0:
        *size = 8;
        return &D_L01_00220A68;
    case 0x14:
        *size = 8;
        return &D_L01_00220A70;
    case 0x13:
        *size = 12;
        return &D_L01_00220A78;
    case 0x11:
        *size = 12;
        return &D_L01_00220A88;
    }
    return 0;
}
