/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0x8];
    s32 fC;
    s32 f10;
};

/* Sets an idle or finished unpacker's source and destination; a source without a destination is
   marked done at once. Returns whether it was accepted. */
s32 func_004A2D90(Type1 *unpacker, s32 source, s32 destination) {
    s32 state;
    s32 accepted;

    state = unpacker->f0;
    accepted = 0;
    if (((state ^ 2) == 0) || ((state ^ 1) == 0)) {
        unpacker->fC = source;
        unpacker->f10 = destination;
        if (source != 0) {
            accepted = 1;
            if (destination == 0) {
                unpacker->f0 = 2;
                goto block_5;
            }
        } else {
block_5:
            accepted = 1;
        }
    }
    return accepted;
}
