#include "common.h"
#include "names/levels.h"

// Returns 0 when the +0x67 byte is 7..11 or the state byte at +0x20 is 3, 5, 6 or 7; otherwise 1.
s32 turret_is_idle(u8 *moby) {
    s32 result;
    s32 code;
    s32 state;

    result = 1;
    code = moby[0x67];
    if (code < 0xC) {
        if (code >= 7) {
            result = 0;
            goto done;
        }
    }
    state = moby[0x20];
    if (state == 7 || state == 3 || state == 5 || state == 6) {
        result = 0;
    }
done:
    return result;
}
