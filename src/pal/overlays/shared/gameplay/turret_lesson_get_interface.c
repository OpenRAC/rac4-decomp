#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

s32 lesson_control_interface = 0;
s32 D_00221798 = 0;

/* PAL: from rac3-decomp's func_L04_003CD280 */
s32 *turret_lesson_get_interface(s32 a0, s32 kind, s32 *size) {
    switch (kind) {
    case 0:
        *size = 12;
        return &lesson_control_interface;
    case 20:
        *size = 8;
        return &D_00221798;
    }
    return 0;
}
