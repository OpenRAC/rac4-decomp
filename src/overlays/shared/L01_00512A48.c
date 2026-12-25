#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 f20;
    char _p21[0x13];
    u8 f34;
};


/* Returns 1 when the state is 11 or higher, or the state is 1 and bit 0 of byte 0x34 is clear. */
s32 func_L01_00512A48(Type1 *moby) {
    s32 result;
    u8 state;

    state = moby->f20;
    result = 0;
    if ((state >= 0xBU) || (((moby->f34 ^ 1) & 1) && (state == 1))) {
        result = 1;
    }
    return result;
}
