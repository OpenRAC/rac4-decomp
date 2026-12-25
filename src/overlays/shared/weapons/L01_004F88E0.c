#include "common.h"

typedef struct Type2 {
    u8 pad0[0x30];
    f32 f30;
} Type2;

typedef struct Type1 {
    u8 pad0[0xAC];
    Type2 *fAC;
} Type1;

typedef struct Type3 {
    u8 pad0[0x40];
    Type1 *f40;
    u8 pad44[0x18];
    f32 f5C;
} Type3;

/* Mirror the owner's incremented timer, or clear the mirror without an owner. */
void func_L01_004F88E0(void *unused, Type3 *state)
{
    if (state->f40 != 0) {
        Type2 *p = state->f40->fAC;
        p->f30 += 1.0f;
        state->f5C = p->f30;
    } else {
        state->f5C = 0.0f;
    }
}
