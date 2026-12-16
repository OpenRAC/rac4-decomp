/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"

#include "vu0.h"

struct Moby;

typedef struct {
    vu0_q f0;
    struct Moby *f10;
    s32 f14;
    u8 pad18;
    u8 f19;
    u8 pad1A[2];
    f32 f1C;
    s32 f20;
} Type1;

/* Initialize the buffer with an object pointer and two input values. */
void func_L01_00592CD0(void *out, struct Moby *moby, s32 mode, f32 value)
{
    Type1 *state = out;

    state->f10 = moby;
    state->f14 = mode;
    state->f1C = value;
    qzero(&state->f0);
    state->f20 = 0;
    state->f19 = 0;
}
