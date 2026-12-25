/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00508278. */
#include "common.h"
#include "names/pal/game.h"

/* Translates an internal crypto error number into a library status code; unknown numbers give
   0x208. */
s32 crypto_error_to_status(u32 error) {
    switch (error) {
    case 0: return 0;
    case 1: return 0x207;
    case 2: return 0x208;
    case 3: return 0x209;
    case 17: return 0x223;
    case 4: return 0x20A;
    case 18: return 0x20B;
    case 5: return 0x20C;
    case 6: return 0x20D;
    case 13: return 0x20F;
    case 12: return 0x210;
    case 7: return 0x215;
    case 11: return 0x216;
    case 9: return 0x217;
    case 10: return 0x218;
    case 15: return 0x201;
    case 16: return 0x206;
    case 19: return 0x226;
    case 20: return 0x227;
    default: return 0x208;
    }
}
