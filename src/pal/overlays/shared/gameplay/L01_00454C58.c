#include "common.h"

s32 D_00221788 = 0;
s32 D_00221798 = 0;

/* PAL: from rac3-decomp's func_L04_003CD280 */
s32 *func_L01_00454C58(s32 a0, s32 kind, s32 *size) {
    switch (kind) {
    case 0:
        *size = 12;
        return &D_00221788;
    case 20:
        *size = 8;
        return &D_00221798;
    }
    return 0;
}
