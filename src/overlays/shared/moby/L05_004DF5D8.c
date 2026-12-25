#include "common.h"

typedef struct L05Type2 {
    char pad[0x144];
    int f144;
} L05Type2;

typedef struct L05Type1 {
    char pad[0x20];
    unsigned char f20;
    char pad2[0xAC - 0x21];
    L05Type2 *fAC;
} L05Type1;

extern void func_00568B98(L05Type1 *o, unsigned char state, int type);

/* When the given hero holds the claim and the state is 3 or 6, sets state 7 and returns 1. */
int func_L05_004DF5D8(L05Type1 *moby, int hero) {
    L05Type2 *vars = moby->fAC;
    unsigned char state;

    if (vars->f144 != hero) {
        return 0;
    }
    state = moby->f20;
    if (state == 3 || state == 6) {
        func_00568B98(moby, 7, -1);
        return 1;
    }
    return 0;
}
