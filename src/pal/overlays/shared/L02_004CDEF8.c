#include "common.h"

typedef struct State {
    u8 pad0[0x70];
    f32 f70[5];
    u16 f84;
} State;

typedef struct Obj {
    u8 pad0[0xAC];
    State *fAC;
} Obj;

extern s32 D_0021DFEC;

void func_L02_004CDEF8(Obj *arg0, s32 arg1)
{
    s32 idx = D_0021DFEC;
    State *state = arg0->fAC;
    s32 n = arg1 * 50.0f;

    n = n * state->f70[idx];
    state->f84 += n;
}