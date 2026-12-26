#include "common.h"
#include "names/pal/level_13.h"
#include "names/pal/levels.h"

s32 D_002217C8 = 0;
s32 switch_box_completion_interface = 0;

/* PAL: from rac3-decomp's func_L04_003CD280 */
s32 *switch_box_interface_get_l13(s32 arg0, s32 id, s32 *size) {
    switch (id) {
    case 0:
        *size = 12;
        return &D_002217C8;
    case 19:
        *size = 12;
        return &switch_box_completion_interface;
    default:
        return 0;
    }
}
