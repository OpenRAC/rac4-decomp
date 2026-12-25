#include "common.h"

/* Sets flag 0x10000 in the label widget's flags and returns 0. */
s32 func_0050E9E8(s32 *widget) {
    widget[3] = widget[3] | 0x10000;
    return 0;
}
