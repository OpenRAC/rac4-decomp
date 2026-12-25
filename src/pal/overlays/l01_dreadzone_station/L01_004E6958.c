#include "common.h"

/* Address-only markers: retail reaches both through $gp. */
s32 D_00222488 = 0;
s32 D_00222498 = 0;

/* PAL: from rac3-decomp's func_L01_003A4938 */
s32 *func_L01_004E6958(s32 a0, s32 query, s32 *size_out) {
    switch (query) {
    case 20:
        *size_out = 8;
        return &D_00222498;
    case 19:
        *size_out = 12;
        return &D_00222488;
    }
    return 0;
}
