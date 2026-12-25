#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x67];
    s8 f67;
    char _p68[0x56];
    u8 fBE;
};
/* Store the byte argument and clear the 0x20 bit in a separate byte field. */

/* Stores a byte at moby +0x67 and clears bit 0x20 of byte +0xBE. */
void func_L01_00591C70(Type1 *moby, s8 value) {
    moby->f67 = value;
    moby->fBE = (u8) (moby->fBE & 0xDF);
}
