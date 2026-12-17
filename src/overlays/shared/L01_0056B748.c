/* cflags: -O1 */
#include "vu0.h"

s32 func_L01_0056B748(u8 *arg0) {
    s32 result;
        s32 available;
        s32 required;
        s32 matching;

        if (!arg0) {
            return 0;
        }
        result = 0;
        if (*(s32 *)(arg0 + 0x19C) > 0) goto done;
        available = *(s32 *)(arg0 + 0x178);
        required = *(s32 *)(arg0 + 0x174);
        matching = available & required;
        if (matching != required) goto done;
        if (!matching && !arg0[0x1DB]) goto done;
        if (arg0[0x1DC]) {
            s32 active = 1;
            result = active;
        }
    done:
        return result;
}
