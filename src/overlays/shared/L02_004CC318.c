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

extern s32 D_0021DF64;

void func_L02_004CC318(Obj *arg0, s32 arg1)
{
    s32 idx = D_0021DF64;
    State *state = arg0->fAC;
    s32 n = arg1 * 60.0f;

    n = n * state->f70[idx];
    state->f84 += n;
}
