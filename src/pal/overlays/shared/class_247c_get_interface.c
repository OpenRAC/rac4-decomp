#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

/* Address-only markers: retail reaches these through $gp ($gp = 0x2259FF in PAL level_01). */
s32 D_00221930 = 0;
s32 D_00221938 = 0;
s32 class_247c_switch_interface = 0;

/* For keys 19 to 21, writes a size of 12, 8 or 4 to `size` and returns the matching global
   block; returns 0 for other keys. From rac3-decomp's func_L01_003A0710. */
s32 *class_247c_get_interface(s32 a0, s32 key, s32 *size) {
    switch (key) {
    case 21:
        *size = 4;
        return &D_00221930;
    case 20:
        *size = 8;
        return &D_00221938;
    case 19:
        *size = 12;
        return &class_247c_switch_interface;
    }
    return 0;
}
