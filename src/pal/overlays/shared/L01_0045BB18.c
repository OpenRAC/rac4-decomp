/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xF8];
    f32 fF8;
} Type2;

typedef struct {
    u8 pad0[0x5F0];
    Type2 *f5F0;
} Type1;

typedef struct {
    u8 pad0[0xAC];
    Type1 *fAC;
} Type3;

typedef void (*Hook)(Type3 *, vu0_q *, vu0_q *);

extern s32 D_00223220;
extern void func_0046D258(Type2 *, s32, vu0_q *);
extern vu0_q func_L01_0045C5D8(Type3 *);
extern f32 func_004756F8(vu0_q, vu0_q, void *, f32, f32);
extern f32 func_00454208(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 func_00454328(f32, f32);
extern vu0_q func_004FF948(void *, f32, f32);
extern Hook *func_0046DD08(s32, s32, s32);

static __inline__ void spawn(Type3 *self, vu0_q *muzzle, vu0_q *velocity) {
    Hook *hook = func_0046DD08(0x99C, 0, 4);

    if (hook != NULL && *hook != NULL) {
        (*hook)(self, muzzle, velocity);
    }
}

/* Lobs an object from the muzzle towards the aim position, at most 30 degrees off the way the
   weapon moby faces, by calling the hook found for class 0x99C. */
void func_L01_0045BB18(Type3 *moby) {
    Type1 *pvars = moby->fAC;
    vu0_q muzzle;
    vu0_q velocity;
    f32 speed = 0.40000004f;
    f32 vertical_speed;
    f32 x;
    f32 turn;

    func_0046D258(pvars->f5F0, 1, &muzzle);
    vertical_speed = func_004756F8(muzzle, func_L01_0045C5D8(moby), NULL, speed, -0.0048f);
    x = vec_x(func_L01_0045C5D8(moby)) - vu0_lane_x(muzzle);
    turn = func_00454370(func_00454208(x, vec_y(func_L01_0045C5D8(moby)) - vu0_lane_y(muzzle)), pvars->f5F0->fF8);
    turn = turn < 0.5235988f ? turn : 0.5235988f;
    turn = turn > -0.5235988f ? turn : -0.5235988f;
    velocity = func_004FF948(&D_00223220, speed, func_00454328(pvars->f5F0->fF8, turn));
    velocity = vu0_set_z(velocity, vu0_float_x(vertical_speed));
    spawn(moby, &muzzle, &velocity);
}
