#include "common.h"
#include "names/level_13.h"
#include "names/levels.h"

s32 D_00221718 = 0;
s32 switch_box_completion_interface = 0;

/* from rac3-decomp's func_L04_003CD280 */
void *switch_box_interface_get_l13(s32 arg0, s32 id, s32 *size) {
    switch (id) {
    case 0:
        *size = 12;
        return &D_00221718;
    case 19:
        *size = 12;
        return &switch_box_completion_interface;
    }
    return 0;
}
