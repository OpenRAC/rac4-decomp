#include "common.h"
#include "names/pal/levels.h"

// Store value at pvar+0x5C, set pvar+0x50 to 250, put the moby in state 3 and set its +0x30 to 0xFF.

typedef struct Type2 {
    char _p0[0x50];
    s16 timer;
    char _p52[0x5C - 0x52];
    s32 f5C;
} Type2;

typedef struct Type1 {
    char _p0[0x20];
    u8 state;
    char _p21[0x30 - 0x21];
    u8 f30;
    char _p31[0xAC - 0x31];
    Type2 *pvars;
} Type1;

void pickup_start_collected_state(Type1 *moby, s32 value) {
    Type2 *p = moby->pvars;

    p->f5C = value;
    moby->state = 3;
    p->timer = 250;
    moby->f30 = 0xFF;
}
