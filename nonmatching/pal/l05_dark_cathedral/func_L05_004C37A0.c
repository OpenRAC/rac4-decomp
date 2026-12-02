/* Not matching yet. BYTES 22/124 (13 words differ).
 * Differing instruction offsets include 0xC, 0x10, 0x14, 0x18 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L05_004C37A0 nonmatching/pal/l05_dark_cathedral/func_L05_004C37A0.c --diff
 */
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

extern MoverEntry *D_L05_00222B18;
extern void func_0046C6B0(u8 *moby);
extern void func_00474368(u8 *moby, s32 state, s32 previous);

void func_L05_004C37A0(u8 *moby)
{
    Mover *mover = (Mover *)moby;
    f32 z = mover->z;
    MoverState *state = mover->state;
    s32 index = state->index;

    state->initialZ = z;
    state->direction = 1;
    state->progress = 0.0f;
    if (index == -1 || D_L05_00222B18[index + 1].f02 <= 0) {
        func_0046C6B0(moby);
    } else {
        state->timer = 0;
        func_00474368(moby, 1, -1);
    }
}
