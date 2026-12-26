/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

/* Maps a system error number to a network error code; unknown numbers give -0x271. */
s32 dnas_socket_error(s32 err)
{
    switch (err) {
    case 116:
        return -0x269;
    case 4:
    case 113:
        return -0x259;
    case 12:
        return -0x26D;
    case 22:
    case 125:
        return -0x270;
    case 127:
        return -0x268;
    case 110:
    case 128:
        return -0x26C;
    case 111:
        return -0x26A;
    case 104:
        return -0x272;
    case 118:
        return -0x26B;
    case 16:
    case 115:
        return -0x271;
    }
    return -0x271;
}
