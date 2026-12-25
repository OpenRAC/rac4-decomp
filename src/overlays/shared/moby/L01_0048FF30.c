#include "common.h"

s32 D_00221BD0 = 0;
s32 D_00221BD8 = 0;

/* from rac3-decomp's func_L01_003A4938 */
s32 *func_L01_0048FF30(s32 a0, s32 selector, s32 *size) {
    switch (selector) {
    case 20:
        *size = 8;
        return &D_00221BD0;
    case 19:
        *size = 12;
        return &D_00221BD8;
    }
    return 0;
}
