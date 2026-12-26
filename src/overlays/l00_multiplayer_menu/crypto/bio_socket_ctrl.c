/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Bio {
    char _p0[0xC];
    s32 is_initialized;
    s32 closes_socket;
    s32 flags;
    char _p18[0x1C - 0x18];
    s32 socket;
} Bio;

s32 func_00505FF8(s32, s32);
s32 bio_socket_destroy(Bio *arg0);

/* Applies a socket BIO control command (set or get descriptor, close flag, others) and returns
   the requested value or status. */
s64 bio_socket_ctrl(Bio *bio, s32 command, s64 argument, s32 *pointer) {
    s64 result = 1;

    switch (command) {
    case 1:
    case 0x80:
        result = 1;
        break;
    case 0x68:
        bio_socket_destroy(bio);
        bio->socket = *pointer;
        bio->closes_socket = (argument & 1) ? 1 : 0;
        bio->is_initialized = 1;
        break;
    case 0x69:
        result = -1;
        if (bio->is_initialized != 0) {
            if (pointer != 0) {
                *pointer = bio->socket;
            }
            result = bio->socket;
        }
        break;
    case 8:
        result = bio->closes_socket;
        break;
    case 9:
        bio->closes_socket = (argument & 1) ? 1 : 0;
        break;
    case 0x66:
        result = func_00505FF8(bio->socket, argument);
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
