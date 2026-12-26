#include "common.h"

typedef struct Type2 {
    u8 pad0[0x30];
    f32 f30;
} Type2;

typedef struct Moby {
    u8 pad0[0xAC];
    Type2 *pvars;
} Moby;

typedef struct MissileVars {
    u8 pad0[0x40];
    Moby *jump_target;
    u8 pad44[0x18];
    f32 f5C;
} MissileVars;

/* Mirror the owner's incremented timer, or clear the mirror without an owner. */
void func_L01_004F88E0(void *unused, MissileVars *state)
{
    if (state->jump_target != 0) {
        Type2 *p = state->jump_target->pvars;
        p->f30 += 1.0f;
        state->f5C = p->f30;
    } else {
        state->f5C = 0.0f;
    }
}
