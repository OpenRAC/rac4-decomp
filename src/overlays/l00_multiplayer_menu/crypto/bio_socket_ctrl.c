/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 {
    char _p0[0xC];
    s32 fC;
    s32 f10;
    s32 f14;
    char _p18[0x1C - 0x18];
    s32 f1C;
} Type1;

s32 func_00505FF8(s32, s32);
s32 bio_socket_destroy(Type1 *arg0);

/* Applies a socket BIO control command (set or get descriptor, close flag, others) and returns
   the requested value or status. */
s64 bio_socket_ctrl(Type1 *bio, s32 command, s64 argument, s32 *pointer) {
    s64 result = 1;

    switch (command) {
    case 1:
    case 0x80:
        result = 1;
        break;
    case 0x68:
        bio_socket_destroy(bio);
        bio->f1C = *pointer;
        bio->f10 = (argument & 1) ? 1 : 0;
        bio->fC = 1;
        break;
    case 0x69:
        result = -1;
        if (bio->fC != 0) {
            if (pointer != 0) {
                *pointer = bio->f1C;
            }
            result = bio->f1C;
        }
        break;
    case 8:
        result = bio->f10;
        break;
    case 9:
        bio->f10 = (argument & 1) ? 1 : 0;
        break;
    case 0x66:
        result = func_00505FF8(bio->f1C, argument);
        break;
    case 0xB:
    case 0xC:
        break;
    case 3:
    case 0x85:
    case 0xA:
    case 0xD:
        result = 0;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
