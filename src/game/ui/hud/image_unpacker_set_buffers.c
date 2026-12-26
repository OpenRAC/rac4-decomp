/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct ImageUnpacker ImageUnpacker;
struct ImageUnpacker {
    s32 state;
    char _p4[0x8];
    s32 source;
    s32 destination;
};

/* Sets an idle or finished unpacker's source and destination; a source without a destination is
   marked done at once. Returns whether it was accepted. */
s32 image_unpacker_set_buffers(ImageUnpacker *unpacker, s32 source, s32 destination) {
    s32 state;
    s32 accepted;

    state = unpacker->state;
    accepted = 0;
    if (((state ^ 2) == 0) || ((state ^ 1) == 0)) {
        unpacker->source = source;
        unpacker->destination = destination;
        if (source != 0) {
            accepted = 1;
            if (destination == 0) {
                unpacker->state = 2;
                goto block_5;
            }
        } else {
block_5:
            accepted = 1;
        }
    }
    return accepted;
}
