#include "common.h"

s32 D_002216D8 = 0;
s32 D_002216E8 = 0;

/* from rac3-decomp's func_L04_003CD280 */
s32 *func_L01_00453980(s32 a0, s32 kind, s32 *size) {
    switch (kind) {
    case 0:
        *size = 12;
        return &D_002216D8;
    case 20:
        *size = 8;
        return &D_002216E8;
    }
    return 0;
}
