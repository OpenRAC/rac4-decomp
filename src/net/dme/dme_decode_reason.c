/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Turns a server reason code from 0 to 9 into the reason stored in out. Returns 0, or 0x17 for a
   null output or an unknown code. */
s32 dme_decode_reason(s32 *reason, s32 code) {
    if (reason == 0) {
        return 0x17;
    }
    switch (code) {
    case 0:
        *reason = 0;
        break;
    case 2:
        *reason = 2;
        break;
    case 3:
        *reason = 3;
        break;
    case 4:
        *reason = 4;
        break;
    case 5:
        *reason = 5;
        break;
    case 6:
        *reason = 6;
        break;
    case 7:
        *reason = 7;
        break;
    case 8:
        *reason = 8;
        break;
    case 9:
        *reason = 9;
        break;
    case 1:
        *reason = 1;
        break;
    default:
        return 0x17;
    }
    return 0;
}
