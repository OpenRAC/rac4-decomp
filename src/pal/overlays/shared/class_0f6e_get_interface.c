#include "common.h"
#include "names/pal/levels.h"

s32 D_L01_00220BE0 = 0;
s32 D_L01_00220BE8 = 0;
s32 D_L01_00220BF0 = 0;
s32 D_L01_00220C00 = 0;

/* Returns the small-data block for the given type and writes its size to *size; 0 for an unknown type. */
s32 *class_0f6e_get_interface(s32 a0, s32 type, s32 *size) {
    switch (type) {
    case 0:
        *size = 8;
        return &D_L01_00220BE0;
    case 0x14:
        *size = 8;
        return &D_L01_00220BE8;
    case 0x13:
        *size = 12;
        return &D_L01_00220BF0;
    case 0x11:
        *size = 12;
        return &D_L01_00220C00;
    }
    return 0;
}
