#include "common.h"

// For a live moby, clear every node of the list at pvar+0x264 and empty the list.

typedef struct Type3 {
    s32 f0;
    char _p4[0x8 - 0x4];
    struct Type3 *f8;
} Type3;

typedef struct Type2 {
    char _p0[0x264];
    Type3 *f264;
} Type2;

typedef struct Type1 {
    char _p0[0x20];
    u8 f20;
    char _p21[0xAC - 0x21];
    Type2 *fAC;
} Type1;

/* Frees every link in the object's link list and empties the list. Does nothing for a missing or
   deleted object. */
void func_L05_00491D18(Type1 *moby) {
    Type2 *vars;
    Type3 *link;
    Type3 *next;

    if (moby == 0 || moby->f20 == 0xFE || moby->f20 == 0xFD) {
        return;
    }
    vars = moby->fAC;
    if (vars == 0) {
        return;
    }
    link = vars->f264;
    while (link != 0) {
        next = link->f8;
        link->f0 = 0;
        link = next;
    }
    vars->f264 = 0;
}
