/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Translates a status code from -514..-500 (or 0) into a message id; -1 for any other code. */
s32 net_error_to_errno(s32 arg0) {
    switch (arg0) {
    case 0:
        return 0;
    case -500:
        return 0x74;
    case -501:
        return 0x71;
    case -502:
        return 0x10;
    case -503:
        return 0x73;
    case -504:
        return 0xC;
    case -505:
    case -506:
        return 0x7D;
    case -507:
        return 0x7F;
    case -508:
        return 0x80;
    case -509:
        return 0x6E;
    case -510:
        return 0x68;
    case -511:
        return 0x6F;
    case -512:
    case -513:
        return 0x16;
    case -514:
        return 0x76;
    }
    return -1;
}
