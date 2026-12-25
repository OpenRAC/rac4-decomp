#include "common.h"

/* Address-only markers: retail reaches these through $gp ($gp = 0x2259FF in PAL level_01). */
s32 D_00221930 = 0;
s32 D_00221938 = 0;
s32 D_00221940 = 0;

/* For keys 19 to 21, writes a size of 12, 8 or 4 to `size` and returns the matching global
   block; returns 0 for other keys. From rac3-decomp's func_L01_003A0710. */
s32 *func_L01_00466FB0(s32 a0, s32 key, s32 *size) {
    switch (key) {
    case 21:
        *size = 4;
        return &D_00221930;
    case 20:
        *size = 8;
        return &D_00221938;
    case 19:
        *size = 12;
        return &D_00221940;
    }
    return 0;
}
