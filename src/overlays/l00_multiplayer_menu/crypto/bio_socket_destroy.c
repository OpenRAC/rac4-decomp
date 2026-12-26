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

void net_socket_close_mp(s32, s32);

/* Closes an owned socket BIO and clears its state. Returns 0 for a null BIO, else 1. */
s32 bio_socket_destroy(Bio *bio) {
    if (bio == 0) {
        return 0;
    }
    if (bio->closes_socket != 0) {
        if (bio->is_initialized != 0) {
            net_socket_close_mp(bio->socket, 2);
            net_socket_close_mp(bio->socket, 2);
        }
        bio->is_initialized = 0;
        bio->flags = 0;
    }
    return 1;
}
