/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x20];
    u8 state;
} Moby;

extern void func_0046D258(Moby *, s32, vu0_q *);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_00495C00(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 *D_0029559C[];

/* Drops one falling spark from an object's joint, twice as large and lasting in state 2. */
void func_L08_004D2240(Moby *moby) {
    f32 scale;
    vu0_q position;
    vu0_q velocity;
    f32 x, y, z;
    u8 *part;

    scale = moby->state == 2 ? 2.0f : 1.0f;
    func_0046D258(moby, 1, &position);
    x = func_00472EB8(0.0f, 0.1f) * 0.020000001f;
    y = func_00472EB8(0.0f, 0.1f) * 0.020000001f;
    z = func_00472EB8(-1.0f, -5.0f) * 0.020000001f;
    velocity = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
    part = func_00495C00(&position, &velocity, (s32)((scale * 10.0f * 5.0f + 2.0f) / 6.0f), func_00472E70(-2, 2), 0x7F407FFF, 0x407FFF, 0,
                         scale * 0.75f * 210000.0f, 52500.0f, -0.00392f);
    if (part != 0) {
        part[9] = 0xF2;
        part[2] = D_0029559C[0][3];
    }
}
