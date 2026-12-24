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

extern s32 D_002239D0;
extern void func_0046C978(Type2 *, s32, vu0_q *);
extern vu0_q func_L01_0045B2F8(Type3 *);
extern f32 func_00474E20(vu0_q, vu0_q, void *, f32, f32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004FE8D8(void *, f32, f32);
extern Hook *func_0046D428(s32, s32, s32);

static __inline__ void spawn(Type3 *self, vu0_q *muzzle, vu0_q *velocity) {
    Hook *hook = func_0046D428(0x99C, 0, 4);

    if (hook != NULL && *hook != NULL) {
        (*hook)(self, muzzle, velocity);
    }
}

/* Throws an object from the turret's muzzle towards the target, at most 30 degrees off the way the turret faces. */
void func_L01_0045A838(Type3 *self) {
    Type1 *vars = self->fAC;
    vu0_q muzzle;
    vu0_q velocity;
    f32 speed = 0.33333334f;
    f32 rise;
    f32 x;
    f32 turn;

    func_0046C978(vars->f5F0, 1, &muzzle);
    rise = func_00474E20(muzzle, func_L01_0045B2F8(self), NULL, speed, -0.0033333334f);
    x = vec_x(func_L01_0045B2F8(self)) - vu0_lane_x(muzzle);
    turn = func_00453B58(func_004539F0(x, vec_y(func_L01_0045B2F8(self)) - vu0_lane_y(muzzle)), vars->f5F0->fF8);
    turn = turn < 0.5235988f ? turn : 0.5235988f;
    turn = turn > -0.5235988f ? turn : -0.5235988f;
    velocity = func_004FE8D8(&D_002239D0, speed, func_00453B10(vars->f5F0->fF8, turn));
    velocity = vu0_set_z(velocity, vu0_float_x(rise));
    spawn(self, &muzzle, &velocity);
}
