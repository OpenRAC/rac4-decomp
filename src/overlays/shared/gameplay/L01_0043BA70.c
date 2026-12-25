#include "common.h"

// Clear +0x98 of every object in the pvar's list at +0x7C (count from pvar+0x6C, minus one).

typedef struct Type5 {
    char _p0[0x98];
    s32 collision;
} Type5;

typedef struct Type4 {
    s32 point_count;
} Type4;

typedef struct Type3 {
    char _p0[0x10];
    Type4 *f10;
} Type3;

typedef struct Type2 {
    char _p0[0x6C];
    Type3 *f6C;
    char _p70[0x7C - 0x70];
    Type5 *parts[1];
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
} Type1;

/* Turns collision off for every part moby of a beam link. */
void func_L01_0043BA70(Type1 *moby) {
    Type2 *vars = moby->fAC;
    Type4 *strip;
    s32 i;

    if (vars->f6C != 0 && (strip = vars->f6C->f10) != 0) {
        for (i = 0; i < strip->point_count - 1; i++) {
            if (vars->parts[i] != 0) {
                vars->parts[i]->collision = 0;
            }
        }
    }
}
