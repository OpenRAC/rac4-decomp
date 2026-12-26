#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 panel_barrier_switch_interface = 0;
s32 D_00221680 = 0;

/* from rac3-decomp's func_L01_003A4938 */
s32 *panel_barrier_get_interface(s32 a0, s32 kind, s32 *size) {
    switch (kind) {
    case 20:
        *size = 8;
        return &D_00221680;
    case 19:
        *size = 12;
        return &panel_barrier_switch_interface;
    }
    return 0;
}
