#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 trigger_relay_progress_interface = 0;
s32 trigger_relay_activation_interface = 0;

/* from rac3-decomp's func_L01_003A4938 */
s32 *trigger_relay_get_interface(s32 a0, s32 selector, s32 *size) {
    switch (selector) {
    case 20:
        *size = 8;
        return &trigger_relay_progress_interface;
    case 19:
        *size = 12;
        return &trigger_relay_activation_interface;
    }
    return 0;
}
