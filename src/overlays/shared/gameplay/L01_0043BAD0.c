#include "common.h"

// Reset +0x98 of each moby in the pvar+0x7C list (count from pvar+0x6C) to its class value +0x10.

typedef struct Type3 {
    char _p0[0x10];
    s32 f10;
} Type3;

typedef struct Type1 {
    char _p0[0x24];
    Type3 *f24;
    char _p28[0x98 - 0x28];
    s32 collision;
    char _p9C[0xAC - 0x9C];
    struct Type2 *fAC;
} Type1;

typedef struct Type5 {
    s32 point_count;
} Type5;

typedef struct Type4 {
    char _p0[0x10];
    Type5 *f10;
} Type4;

typedef struct Type2 {
    char _p0[0x6C];
    Type4 *f6C;
    char _p70[0x7C - 0x70];
    Type1 *parts[1];
} Type2;

/* Gives every part moby of a beam link the collision of its class again. */
void func_L01_0043BAD0(Type1 *moby) {
    Type2 *vars = moby->fAC;
    Type5 *strip;
    Type1 *part;
    s32 i;

    if (vars->f6C == 0) {
        return;
    }
    strip = vars->f6C->f10;
    if (strip == 0) {
        return;
    }
    for (i = 0; i < strip->point_count - 1; i++) {
        part = vars->parts[i];
        if (part != 0) {
            part->collision = part->f24->f10;
        }
    }
}
