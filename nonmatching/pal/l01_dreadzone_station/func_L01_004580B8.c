/* PAL SCES_532.85 near miss. SIZE 96/104.
 * Retail can read the state byte before testing the pointer. Callers can
 * pass NULL, so this draft checks the pointer before reading the byte.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004580B8
 * nonmatching/pal/l01_dreadzone_station/func_L01_004580B8.c --diff.
 */
#include "common.h"

extern u8 func_00483340(void);

/* Report whether this station object should take the active path. */
s32 func_L01_004580B8(u8 *arg0) {
    s32 result;
    u8 state;

    result = 0;
    if (func_00483340() == 1 || arg0 == NULL) {
        result = 1;
    } else {
        state = arg0[0x20];
        if (state == 4) {
            result = 1;
        } else if (state == 0xFE || state == 0xFD) {
            result = 1;
        }
    }
    return result;
}
