#include "common.h"

s32 D_00221DA0 = 0;
s32 D_00221DB0 = 0;

/* Returns a moby class's function table for a selector: selector 17 gives D_00221DA0 (size 12),
   18 gives D_00221DB0 (size 8); the size is stored in *size. Returns 0 for any other selector. From rac3-decomp's func_L04_00313D88. */
s32 *func_L01_004AE7D8(s32 a0, s32 selector, s32 *size) {
    switch (selector) {
    case 17:
        *size = 12;
        return &D_00221DA0;
    case 18:
        *size = 8;
        return &D_00221DB0;
    }
    return 0;
}
