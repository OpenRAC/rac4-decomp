/* Not matching yet. BYTES 26/104 (8 words differ).
 * The prologue and delay slots differ. The draft reads the state byte before the null check, following the target instruction order.
 * Reproduce with
 * python tools/check_func.py --version pal func_L01_004580B8 nonmatching/pal/l01_dreadzone_station/func_L01_004580B8.c --diff
 */
#include "common.h"

extern s32 func_00483D08();

/* Report whether this station object should take the active path. */
s32 func_L01_004580B8(u8 *arg0) {
    s32 result;
    u8 state;

    result = 0;
    if (func_00483D08() == 1) {
        result = 1;
    } else {
        state = arg0[0x20];
        if (state == 4) {
            result = 1;
        } else if (arg0 == 0 || state == 0xFE || state == 0xFD) {
            result = 1;
        }
    }
    return result;
}
