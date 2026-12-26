#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 lesson_control_interface = 0;
s32 D_002216E8 = 0;

/* from rac3-decomp's func_L04_003CD280 */
s32 *turret_lesson_get_interface(s32 a0, s32 kind, s32 *size) {
    switch (kind) {
    case 0:
        *size = 12;
        return &lesson_control_interface;
    case 20:
        *size = 8;
        return &D_002216E8;
    }
    return 0;
}
