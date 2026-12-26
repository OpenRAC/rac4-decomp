#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0x67];
    s8 phase;
    char _p68[0x56];
    u8 fBE;
};
/* Store the byte argument and clear the 0x20 bit in a separate byte field. */

/* Stores a byte at moby +0x67 and clears bit 0x20 of byte +0xBE. */
void moby_set_phase(Moby *moby, s8 value) {
    moby->phase = value;
    moby->fBE = (u8) (moby->fBE & 0xDF);
}
