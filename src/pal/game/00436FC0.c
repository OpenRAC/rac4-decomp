#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct State {
    u128 f0;
    u8 pad10[0x10];
    u128 f20;
    s32 pad30;
    s32 f34;
    s32 f38;
    f32 f3C;
    s32 pad40;
    s32 f44;
    s32 f48;
} State;

typedef struct Moby {
    u8 pad0[0x10];
    u128 f10;
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    u16 f32;
    u8 pad34[4];
    u64 f38;
    u8 pad40[0xAC - 0x40];
    State *fAC;
    u8 padB0[8];
    struct Moby *fB8;
} Moby;

extern Moby *func_0046C1F0(s32 classId, s32 privateSize);

/* Spawns a class 0x1869 object owned by parent, with its start and target quadwords. */
Moby *func_00436FC0(Moby *parent, u128 start, u128 target, s32 arg3, f32 arg5, s32 arg4) {
    Moby *moby = func_0046C1F0(0x1869, 0x80);

    if (moby != 0) {
        State *state;

        moby->f30 = 0xFF;
        moby->f32 = 0xFF;
        moby->f31 = 1;
        moby->f20 = 0;
        moby->fB8 = parent;
        state = moby->fAC;
        moby->f38 = parent->f38;
        moby->f10 = state->f0;
        state->f48 = arg4;
        state->f0 = start;
        state->f20 = target;
        state->f3C = arg5;
        state->f44 = arg3;
        state->f38 = 0;
        state->f34 = 0;
    }
    return moby;
}
