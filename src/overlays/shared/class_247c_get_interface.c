#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 D_00221880 = 0;
s32 D_00221888 = 0;
s32 class_247c_switch_interface = 0;

/* For keys 19 to 21, writes a size of 12, 8 or 4 to `size` and returns the matching global
   block; returns 0 for other keys. From rac3-decomp's func_L01_003A0710. */
s32 *class_247c_get_interface(s32 a0, s32 key, s32 *size) {
    switch (key) {
    case 21:
        *size = 4;
        return &D_00221880;
    case 20:
        *size = 8;
        return &D_00221888;
    case 19:
        *size = 12;
        return &class_247c_switch_interface;
    }
    return 0;
}
