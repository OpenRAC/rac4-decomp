#include "common.h"

typedef struct {
    s32 index;
    u8 pad04[0xC];
    f32 progress;
    f32 initialZ;
    u8 direction;
    u8 pad19[7];
    s32 target;
    s32 delay;
    s32 timer;
    u8 active;
    u8 pending;
    u8 done;
} MoverState;

typedef struct {
    u8 pad00[0x18];
    f32 z;
    u8 pad1C[0x14];
    u8 marker;
    u8 pad31[0x7B];
    MoverState *state;
} Mover;

typedef struct {
    u8 pad00[2];
    s16 f02;
    u8 pad04[0x2C];
} MoverEntry;

typedef struct {
    u8 pad00[0x30];
    MoverEntry entries[0];
} MoverTable;

extern u8 *D_L05_00222B18;
extern void func_0046BDD0(u8 *moby);
extern void func_00473A88(u8 *moby, u8 state, s32 previous);

void func_L05_004C37A0(u8 *moby)
{
    Mover *mover = (Mover *)moby;
    MoverState *state;
    f32 z;
    s32 index;
    s32 invalid;
    u8 direction;

    do {
        direction = 1;
        z = mover->z;
        do {
            invalid = -1;
        } while (0);
    } while (0);
    state = mover->state;
    index = state->index;

    state->initialZ = z;
    state->direction = direction;
    state->progress = 0.0f;
    if (index == invalid || ((MoverTable *)D_L05_00222B18)->entries[index].f02 <= 0) {
        func_0046BDD0(moby);
    } else {
        state->timer = 0;
        func_00473A88(moby, 1, -1);
    }
}
