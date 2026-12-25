#include "common.h"

s32 D_002223D8 = 0;
s32 D_002223E8 = 0;

/* from rac3-decomp's func_L01_003A4938 */
s32 *func_L01_004E49A0(s32 a0, s32 query, s32 *size_out) {
    switch (query) {
    case 20:
        *size_out = 8;
        return &D_002223E8;
    case 19:
        *size_out = 12;
        return &D_002223D8;
    }
    return 0;
}
