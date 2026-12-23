#include "common.h"

/* Accept attribute 1 without storing it. Return zero for this selector
 * or an error. */
s32 func_L00_00518A08(void *unused, s32 which) {
    if (which == 1) {
        return 0;
    }
    return 0x2722;
}
