#include "common.h"

// Calls func_L01_00446060 when the moby's state (+0x20) is 0, then sets pvar+0x16 to 1.

typedef struct Type2 {
    char _p0[0x16];
    u8 want_off;
} Type2;

typedef struct Type1 {
    char _p0[0x20];
    u8 f20;
    char _p21[0xAC - 0x21];
    Type2 *fAC;
} Type1;

extern void func_L01_00446060(Type1 *arg0);

/* Asks the barrier to turn off, setting it up first if it has not run yet. */
void func_L01_00446728(Type1 *moby) {
    Type2 *vars = moby->fAC;

    if (moby->f20 == 0) {
        func_L01_00446060(moby);
    }
    vars->want_off = 1;
}
