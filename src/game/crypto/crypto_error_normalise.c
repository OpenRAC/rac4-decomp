/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_0050CA80. */
#include "common.h"
#include "names/game.h"

/* Maps a big number library error to the shorter crypto error numbers; unknown codes pass
   through. */
s32 crypto_error_normalise(s32 code)
{
    if (code == 0) {
        return 0;
    }
    switch (code) {
    case 0x64:
    case 0x65:
    case 0x1F4:
    case 0x1F5:
    case 0x1F7:
    case 0x1F8:
    case 0x1FB:
    case 0x3EA:
    case 0x3EF:
    case 0x3F1:
    case 0x3F2:
    case 0x3F3:
    case 0x3F4:
    case 0x4B1:
    case 0x4B2:
    case 0x4B3:
        return 5;
    case 0x101:
    case 0x102:
    case 0x103:
    case 0x104:
        return 5;
    case 0x105:
        return 5;
    case 0x1F9:
    case 0x3F0:
        return 10;
    case 0x100:
        return 16;
    case 0x106:
        return 5;
    case 0x107:
        return 7;
    case 0x108:
        return 5;
    case 0x109:
        return 5;
    case 0x10A:
        return 5;
    case 0x10B:
        return 5;
    case 0x10C:
        return 10;
    case 0x3E9:
        return 16;
    }
    return code;
}
