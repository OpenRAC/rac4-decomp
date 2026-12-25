/* cflags: -mvu0-use-vf0-vf2  */
#include "common.h"
#include "vu0.h"
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"

typedef struct { u8 p0[0x2C8]; s32 f2C8; } Vehicle;
typedef struct { u8 p0[0x67]; u8 f67; } Obj;

extern s32 D_001723F8[];
extern s32 func_00472E40(s32);
extern f32 func_00472EB8(f32, f32);
extern void func_0046D258(Obj *, s32, vu0_q *);
extern void func_L01_0042FA70(vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);
extern s32 D_L00_00222390;
f32 D_L01_00220930 = 0.7f;
f32 D_L01_00220934 = -11.0f;
f32 D_L01_00220938 = 3.0f;


/* While the moby is in state 9 with time left, emits particles at three of its points and, at one picked at random, a small explosion. */
void func_L01_006B7330(Vehicle *vehicle, Obj *moby, s32 choices, s32 *ids)
{
    s32 i;
    s32 burst;
    vu0_q point;
    vu0_q vel;
    f32 size;

    if (moby->f67 != 9) {
        return;
    }
    if (vehicle->f2C8 - 100 < D_001723F8[0]) {
        return;
    }
    burst = func_00472E40(15) ? -1 : func_00472E40(choices);
    vel = vu0_join(vu0_pair_const_q(0, 0), vu0_z_and_zero(D_L01_00220938 * 0.020000001f));
    for (i = 0; i < 3; i++) {
        size = func_00472EB8(D_L01_00220930, D_L01_00220930 + 0.3f);
        func_0046D258(moby, ids[i], &point);
        func_L01_0042FA70(point, vel, -100000.0f, size, D_L01_00220934, 10, 2, 0, 2, 0x40, 0);
        func_L01_0042FA70(point, vel, -100000.0f, size, D_L01_00220934, 20, 2, 0, 2, 0x40, 0);
        if (burst == i) {
            explosion_spawn(*(PalEffectQuad *)&point, 0, 5, 0, 5, 10, 0, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                *(PalEffectQuad *)&D_L00_00222390);
        }
    }
}
