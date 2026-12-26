#include "common.h"
#include "names/levels.h"

// Clear +0xC, +0x14, +0x1C and +0x20.

typedef struct Bio {
    char _p0[0xC];
    s32 is_initialized;
    char _p10[0x14 - 0x10];
    s32 flags;
    char _p18[0x1C - 0x18];
    s32 socket;
    s32 f20;
} Bio;

/* Clears the descriptor, state and data fields of a new socket BIO and returns 1. */
s32 bio_socket_init(Bio *bio) {
    bio->is_initialized = 0;
    bio->socket = 0;
    bio->f20 = 0;
    bio->flags = 0;
    return 1;
}
