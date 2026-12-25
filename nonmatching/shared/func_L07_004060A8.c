/* Not matching yet: BYTES 44/332 (13 words differ) (tools/try_func.py func_L07_004060A8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Moby {
    char _p0[0x70];
    f32 f70;
    char _p74[0x4C];
    vu0_q fC0[3];
} Moby;

extern f32 D_0022248C;
extern s32 func_00472560(s32);
extern vu0_q func_L01_0059EF68(Moby *, vu0_q, f32, f32, f32);
extern void func_L07_004061F8(Moby *, vu0_q, vu0_q, f32, f32, f32, f32, f32, s32, s32, f32);

// While the lights are low, throws a spark now and then from the top and the bottom of a lamp.
void func_L07_004060A8(Moby *moby) {
    vu0_q pos[1];

    if (D_0022248C < 0.9f && func_00472560(0xB) == 0) {
        vu0_q *basis = moby->fC0;
        pos[0] = func_L01_0059EF68(moby, pos[0], 0.0f, 0.0f, moby->f70 * 6.5f);
        func_L07_004061F8(moby, pos[0], basis[2], moby->f70 * 550.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0.2f);
        pos[0] = func_L01_0059EF68(moby, pos[0], 0.0f, 0.0f, moby->f70 * 18.0f);
        func_L07_004061F8(moby, pos[0], vu0_neg_xyz(basis[2]), moby->f70 * 550.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0.2f);
    }
}
