#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x5C0];
    f32 angles[4];
    u8 pad5D0[0x10];
    vu0_q f5E0;
} State;

extern f32 rand_range(f32, f32);

/* Gives the object four random angles and clears the vector after them. */
void func_L01_004ABC98(u8 *object) {
    State *state = *(State **)(object + 0xAC);
    u64 zero;

    state->angles[0] = rand_range(-3.1415927f, 3.1415927f);
    state->angles[1] = rand_range(-3.1415927f, 3.1415927f);
    state->angles[2] = rand_range(-3.1415927f, 3.1415927f);
    state->angles[3] = rand_range(-3.1415927f, 3.1415927f);
    zero = vu0_pair_const(0, 0);
    state->f5E0 = vu0_join(zero, zero);
}
