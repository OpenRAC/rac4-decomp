#include "common.h"

s32 D_00221C70 = 0;
s32 D_00221C78 = 0;

/* Interface query: selector 20 gives an 8-byte table and 19 a 12-byte one, storing the size;
   other selectors give 0. From rac3-decomp's func_L01_003A4938. */
s32 *func_L01_00493920(s32 a0, s32 selector, s32 *size_out) {
    switch (selector) {
    case 20:
        *size_out = 8;
        return &D_00221C70;
    case 19:
        *size_out = 12;
        return &D_00221C78;
    }
    return 0;
}
